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
    locked=rd(r/'locked.json')
    for q in locked['packages'].values():
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in locked['old']+locked['new']:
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
    assert rows==locked['files'] and list(rows)==list(locked['files'])
    save('public-inputs',rows);save('public-records',checks)
    stages=['base','bb','arm','ppc','entry']
    spec=rd(r/'protocol.json')
    assert stages==spec['stages'] and host=='x86_64'
    images=[w/('api-'+tag) for tag in stages]
    digests=[sha(path.read_bytes())for path in images]
    assert len(set(digests))==5 and all(sha((w/('api-'+t+'-copy')).read_bytes())==h for t,h in zip(stages,digests))
    assert digests==spec['images']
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
        modes=(0,2) if arch=='aarch64' else (2,3)
        for mode in modes:lookup[key+'/'+str(mode)]=(arch,path,addr,mode)
    assert list(lookup)==spec['keys']
    def go(k,slot,reps):
        arch,path,addr,mode=lookup[k]
        active.unlink(missing_ok=True);os.link(slots[slot],active)
        v=list(map(int,get('setarch',host,'-R',active,arch,path,str(mode),str(reps),str(addr),*([path.with_suffix('.tsv')] if k.startswith('vlc-') else [])).split()))
        assert len(v)==6 and min(v[:3])>0
        return v
    for k in lookup:
        warm=[go(k,i,1)for i in range(5)]
        assert all(z[2:]==warm[0][2:]for z in warm)
        assert 4*(warm[0][2]+warm[0][3])==lookup[k][1].stat().st_size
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
        keys=list(lookup);rng.shuffle(keys)
        out['epochs'].append(dict(ids=ids,order=keys))
        for key in keys:
            rec=out['cases'][key]
            seq=list(range(6));rng.shuffle(seq)
            readings=[]
            for j in seq+seq[::-1]:
                z=go(key,ids.index(1 if j==5 else j),rec['reps'])
                assert z[2:]==rec['truth']
                readings.append(z[:2])
            rec['blocks'].append([seq,readings])
        if b%5==4:save('trial',out)
    assert sorted(os.sched_getaffinity(0))==out['affinity']
    save('trial',out)
