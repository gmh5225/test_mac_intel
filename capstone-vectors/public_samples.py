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
    assert digests[:4]==spec["known"]
    from equal_schedule import run as run_equal,validate
    assert sha((r/'equal_schedule.py').read_bytes())==spec['schedule_sha']
    sources=images+[w/('api-'+tag+'-copy')for tag in stages]
    slots=[w/('client-'+str(i))for i in range(10)]
    active=w/'active-mixed'
    from shutil import copyfile
    for i,slot in enumerate(slots):copyfile(sources[i],slot);slot.chmod(0o755)
    inodes=[p.stat().st_ino for p in slots];assert len(set(inodes))==10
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
    def go(k,slot,reps):
        arch,path,addr,mode=lookup[k]
        active.unlink(missing_ok=True);os.link(slots[slot],active)
        v=list(map(int,get('setarch',host,'-R',active,arch,path,str(mode),str(reps),str(addr),*([path.with_suffix('.tsv')] if k.startswith('vlc-') else [])).split()))
        assert len(v)==6 and min(v[:3])>0
        return v
    assert spec['hashes']==digests and spec['blocks']==121 and spec['min_ms']==24
    assert all(lookup[k]for k in spec['inputs'])
    slots=slots[:2];inodes=inodes[:2];out['inodes']=inodes
    payloads={ix:images[ix].read_bytes()for ix in (0,2,4)}
    def install(slot,ix):
        active.unlink(missing_ok=True)
        p=slots[slot]
        # Reuse inode and file pages in place. Validate before every exec.
        data=payloads[ix]
        with p.open('r+b')as f:
            f.write(data);f.truncate(len(data))
        assert p.stat().st_ino==inodes[slot] and sha(p.read_bytes())==digests[ix]
    for key,ix in spec['inputs'].items():
        warm=[]
        for slot,j in enumerate((ix,4)):
            install(slot,j);warm.append(go(key,slot,1))
        assert warm[0][2:]==warm[1][2:]
        n=max(1,math.ceil(spec['min_ms']*1e6/min(z[0]for z in warm)))
        truth=go(key,0,n)[2:]
        assert truth[:2]==[x*n for x in warm[0][2:4]] and truth[3]==(warm[0][5]*n)%2**64
        out['cases'][key]=dict(warm=warm,reps=n,truth=truth)
    save('trial',out)
    for b in range(spec['blocks']):
        block={}
        order=list(spec['inputs']);rng.shuffle(order)
        for key in order:
            ix=spec['inputs'][key]
            left=rng.randrange(2)
            base0=[left,1-left,1-left,left];readings=[]
            for label in base0:
                first=rng.randrange(2)
                phase=[]
                for slot in (first,1-first):
                    j=(ix,4)[label^slot]
                    install(slot,j)
                    v=go(key,slot,out['cases'][key]['reps'])
                    assert v[2:]==out['cases'][key]['truth']
                    phase.append([slot,j,*v[:2]])
                readings.append(phase)
            block[key]=readings
        out['epochs'].append(block)
        if b%20==0:save('trial',out)
    save('trial',out)
    paths={}
    trial_data=out
    for key,ix in spec['inputs'].items():
        arch,path,addr,mode=lookup[key]
        for j in (ix,4):
            tag=stages[j]
            install(0,j);os.link(slots[0],active)
            out=w/'foreign.cg'
            value=list(map(int,get('setarch',host,'-R','valgrind','--quiet','--tool=callgrind','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--callgrind-out-file='+str(out),'--log-file='+str(w/'cg.log'),active,arch,path,str(mode),'1',str(addr)).split()))
            assert value[2:]==trial_data['cases'][key]['warm'][0][2:]
            # Compare only code executed in functions whose ELF symbols we can identify.
            with active.open('rb')as stream:
                elf=ELFFile(stream)
                info={}
                for symbol in elf.get_section_by_name('.symtab').iter_symbols():
                    idx=symbol['st_shndx'];nm=symbol.name
                    if symbol['st_info']['type']!='STT_FUNC' or not symbol['st_size'] or type(idx)!=int:continue
                    sec=elf.get_section(idx)
                    info.setdefault(nm,[]).append((symbol['st_value'],symbol['st_size'],sec.name))
                addresses={};counts={};calls={};owner='';callee='';skip=False
                for line in out.read_text(errors='replace').splitlines():
                    if line.startswith('fn='):owner=line[3:]
                    elif line.startswith('cfn='):callee=line[4:]
                    elif line.startswith('calls='):
                        if callee in info:calls[callee]=calls.get(callee,0)+int(line[6:].split()[0])
                        skip=True
                    elif line.startswith(('jump=','jcnd=')):skip=True
                    elif line.startswith('0x'):
                        pair=line.split()
                        if not skip and owner in info and len(pair)==2:
                            pc=int(pair[0],16)
                            if any(a<=pc<a+l for a,l,_ in info[owner]):
                                counts[owner]=counts.get(owner,0)+int(pair[1])
                                addresses[pc]=addresses.get(pc,0)+int(pair[1])
                        skip=False
                live={}
                for func,sz in counts.items():
                    for a,l,section in info[func]:
                        seq=[(pc,addresses[pc])for pc in range(a,a+l) if pc in addresses]
                        if not seq:continue
                        stream.seek(elf.get_section_by_name(section)['sh_offset']+a-elf.get_section_by_name(section)['sh_addr'])
                        live[hex(a)]=[func,section,l,hashlib.sha256(stream.read(l)).hexdigest(),sum(v for pc,v in seq),hashlib.sha256(json.dumps(seq).encode()).hexdigest()]
            out.unlink()
            paths.setdefault(key,{})[tag]=dict(result=value[2:],live=live,calls=calls)
            save('profiles',paths)
    assert sorted(os.sched_getaffinity(0))==trial_data['affinity']
