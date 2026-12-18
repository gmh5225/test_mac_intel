from vlc import cases as vlc_cases
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
import hashlib,io,json,math,os,random,subprocess as sp
def check_public(r,w,base,cases,save,host):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json')
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    test=w/'foreign-check';run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',test)
    rows={};files={};checks={}
    for q in rd(r/'training.json'):
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in (('ls','cat','cp') if arch in ('arm','arm64','riscv64','ppc64el','mips64el') else ('ls',)):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data();address=sec['sh_addr'];key=arch+'-'+cmd
            if arch=='arm':assert sha(raw)==ref[cmd]['text'] and sha(data)==ref[cmd]['binary'] and address==ref[cmd]['address']
            if cmd=='ls':assert sha(raw)==foreign[arch]['text'] and sha(data)==foreign[arch]['binary']
            path=w/(key+'.text');path.write_bytes(raw);files[key]=('aarch64' if arch=='arm64' else arch,path,address);rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=address)
            checks[key]={}
            for t in ('bb','arm','ppc','entry'):
                values=list(map(int,get(test,w/'base.so',w/(t+'.so'),path,arch).split()));assert len(values)==3 and min(values)>0
                checks[key][t]=values
            assert checks[key]['entry'][0] > 0 and len(set(map(tuple,checks[key].values())))==1
        deb.unlink()
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];addr,={int(line.split()[2])-int(line.split()[0]) for line in index.read_text().splitlines()};files[name]=('i386' if bits=='32' else 'amd64',f,addr)
        rows[name]=dict(text=sha(f.read_bytes()),bytes=f.stat().st_size,address=addr)
    assert len(files)==19 and len(checks)==15
    save('public-records',checks);save('public-inputs',rows)
    exe=w/'riscv-domain';run('clang++','-std=c++17','-O2','-I',base/'include',r/'riscv-domain.cpp','-ldl','-o',exe);domain={}
    for tag in ('entry',):
        values=list(map(int,get(exe,w/'base.so',w/(tag+'.so'),files['riscv64-ls'][1],'riscv64').split()))
        assert len(values)==3 and values[0]>8000000 and min(values)>0
        domain[tag]=values
    save('riscv-domain',domain)
    for name in ('putty-32-0.85', 'putty-64-0.85', 'jpeg-avx2-i386', 'libmvec-amd64'):
        arch, path, address = files[name]
        files[name+'-att'] = ('att-'+arch, path, address)
    vlc, evidence = vlc_cases(w, rd(r/'vlc.json'))
    save('vlc-inputs', evidence)
    for name in ('vlc-x264-sse2', 'vlc-avcodec-avx2'):
        data, index, _ = vlc[name]
        assert data.suffix == ".text" and index.suffix == ".tsv" and data.with_suffix(".tsv") == index
        address = min(int(line.split()[2]) - int(line.split()[0]) for line in index.read_text().splitlines())
        files[name] = ('i386', data, address)
        files[name+'-att'] = ('att-i386', data, address)
    assert len(files) == 27 and {'vlc-x264-sse2','vlc-avcodec-avx2'} <= files.keys()
    stages=['base','bb','arm','ppc','entry']
    spec=rd(r/'protocol.json')
    assert stages==spec['stages'] and host=='x86_64'
    images=[w/('api-'+tag) for tag in stages]
    digests=[sha(path.read_bytes())for path in images]
    assert len(set(digests))==5 and all(sha((w/('api-'+t+'-copy')).read_bytes())==h for t,h in zip(stages,digests))
    assert digests==spec["all_sha"] and digests[:4]==spec["known"]
    slots=[w/('client-'+str(i))for i in range(5)]
    active=w/'active-mixed'
    from shutil import copyfile
    for i,slot in enumerate(slots):copyfile(images[i],slot);slot.chmod(0o755)
    inodes=[p.stat().st_ino for p in slots];assert len(set(inodes))==5
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    seed='mixed:'+os.environ['GITHUB_RUN_ID']+':'+os.environ['RUNNER_NAME']
    rng=random.Random(seed)
    out=dict(seed=seed,digests=digests,affinity=sorted(os.sched_getaffinity(0)),protocol=spec,
             exact=digests[:2]==spec['reference'],inodes=inodes,cases={},epochs=[])
    lookup={}
    for key,(arch,path,addr) in files.items():
        modes=range(1,3) if arch.startswith('att-') else range(1) if key in ('vlc-x264-sse2','vlc-avcodec-avx2') else range(4 if arch in ('ppc64el','mips64el','riscv64') else 3)
        for mode in modes:
            lookup[key+'/'+str(mode)]=(arch,path,addr,mode)
    assert len(lookup)==80
    lookup={k:lookup[k]for k in spec['records']}
    assert rows['libmvec-amd64']==spec['fixture']
    def go(k,slot,reps):
        arch,path,addr,mode=lookup[k]
        active.unlink(missing_ok=True);os.link(slots[slot],active)
        v=list(map(int,get('setarch',host,'-R',active,arch,path,str(mode),str(reps),str(addr),*([path.with_suffix('.tsv')] if k.startswith('vlc-') else [])).split()))
        assert len(v)==6 and min(v[:3])>0
        return v
    for k in lookup:
        warm=[go(k,i,1)for i in range(5)]
        assert all(z[2:]==spec['records'][k]for z in warm)
        n=max(1,math.ceil(spec['min_ms']*1e6/min(z[0]for z in warm)))
        truth=go(k,0,n)[2:]
        assert truth[:2]==[x*n for x in warm[0][2:4]]
        out['cases'][k]=dict(warm=warm,reps=n,truth=truth,blocks=[])
    save('trial',out)
    for b in range(spec['blocks']):
        if b%5==0:
            perm=list(range(5));rng.shuffle(perm)
            shifts=list(range(5));rng.shuffle(shifts)
        ids=[perm[(j+shifts[b%5])%5]for j in range(5)]
        active.unlink(missing_ok=True)
        for i,v in enumerate(ids):
            copyfile(images[v],slots[i])
            assert slots[i].stat().st_ino==inodes[i] and sha(slots[i].read_bytes())==digests[v]
        keys=[(k,a)for k in lookup for a in ('balanced','repeat-bb','repeat-entry')]
        rng.shuffle(keys)
        out['epochs'].append(dict(ids=ids,order=keys))
        for key,arm in keys:
            rec=out['cases'][key]
            seq=list(range(5))
            if arm!='balanced':seq.append(5)
            rng.shuffle(seq)
            readings=[]
            for j in seq+seq[::-1]:
                label=j if j!=5 else (1 if arm=='repeat-bb'else 4)
                val=go(key,ids.index(label),rec['reps'])
                assert val[2:]==rec['truth']
                readings.append(val[:2])
            rec['blocks'].append([arm,seq,readings])
        if b%5==4:save('trial',out)
    assert sorted(os.sched_getaffinity(0))==out['affinity']
    save('trial',out)
    from census import census
    census(w,images,files['libmvec-amd64'][1],files['libmvec-amd64'][2],out,get,save)
