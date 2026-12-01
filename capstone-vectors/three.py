"""Build a placement control from the same Clang assembly as the real candidate."""
from pathlib import Path
import hashlib,json,math,os,platform,random,re,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
from compare_images import compare as compare_elf
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args,**kwargs):sp.run(args,check=True,**kwargs)
    def get(*args):return sp.check_output(args,text=True).strip()
    rd=lambda p:json.loads(p.read_bytes())
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    stages=('base','shadow','active')
    isa=platform.machine()
    source=rd(r/'source.json')
    def link(stage,archive):
        score=w/('score-'+stage)
        run('clang++',w/'driver.o',archive,ice_lib,*flags,'-o',score)
        if stage=='reassembled':return
        run('clang++',w/'att.o',archive,ice_lib,*flags,'-o',w/('att-'+stage))
        run('clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',archive,*flags,'-o',w/('foreign-'+stage))
        from public_clients import link as public_link
        public_link(r,w,base,archive,flags,stage,save)
        for tag in ('score','att','foreign'):
            shutil.copyfile(w/(tag+'-'+stage),w/(tag+'-'+stage+'-copy'))
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include',r/'reference.cpp',lib,ice_lib,*flags,'-o',w/'reference')
    link('base',lib)
    final=rd(r/'expected-images.json')[isa]
    assert final['base']==[sha(lib),sha(w/'score-base')]
    images={'base':dict(archive=sha(lib),executable=sha(w/'score-base'),commit=source['base']['commit'])}
    patch=r/'active.patch';assert sha(patch)==source['active']['sha256']
    get('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree')==source['active']['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    link('active',lib)
    assert final['active']==[sha(lib),sha(w/'score-active')]
    images['active']=dict(archive=sha(lib),executable=sha(w/'score-active'),commit=source['active']['commit'])
    entry,=[c for c in rd(build/'compile_commands.json')if Path(c['file']).name=='X86DisassemblerDecoder.c']
    cmd=shlex.split(entry['command'])
    assembly=w/'decoder.s';cmd[cmd.index('-o')+1]=str(assembly);cmd[cmd.index('-c')]='-S'
    run(*cmd,cwd=entry['directory'])
    asm=assembly.read_text()
    caller='decodeScanResultFallback'
    start=re.search(r'^'+caller+r':',asm,re.M).start()
    end=re.search(r'^\s*\.size\s+'+caller+r',',asm[start:],re.M).start()+start
    body=asm[start:end]
    old='decodeVex2OrGenericScan';new='decodeScanResultGeneric'
    changed,n=re.subn(r'(?m)^(\s*(?:callq?|jmpq?|bl?)\s+)'+old+r'(?=\s|@|$)',r'\g<1>'+new,body)
    assert n=={'x86_64':1,'aarch64':2}[isa] and old not in changed,(isa,n,[l for l in body.splitlines()if old in l])
    proof=dict(isa=isa,compiler=get('clang','--version'),branch_count=n,original_assembly=sha(assembly),old_target=old,new_target=new)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'guard-scan.cpp','-ldl','-o',w/'domain')
    def shared(name,archive):
        so=w/(name+'.so')
        run('clang','-shared','-fPIC','-Wl,--whole-archive',archive,'-Wl,--no-whole-archive','-lm','-o',so)
        return so
    for stage,body2 in [('reassembled',body),('shadow',changed)]:
        folder=w/stage;folder.mkdir();out=folder/'decoder.s'
        out.write_text(asm[:start]+body2+asm[end:])
        member=folder/'X86DisassemblerDecoder.c.o'
        run(cmd[0],'-c','-x','assembler',out,'-o',member)
        alt=folder/'libcapstone.a';shutil.copyfile(lib,alt)
        run('ar','rD',alt,member);assert get('ar','t',alt)==get('ar','t',lib)
        link(stage,alt)
        if stage=='reassembled':
            same=compare_elf(w/'score-active',w/'score-reassembled')
            assert same['layout_identical'] and set(same['changed_sections'])<={'.note.gnu.build-id'},(isa,same)
            proof['reassembled']=dict(assembly=sha(out),member=sha(member),score=sha(w/'score-reassembled'),alloc_except_build_id_identical=True)
        else:
            images[stage]=dict(archive=sha(alt),executable=sha(w/'score-shadow'),commit=source['active']['commit'],diagnostic_redirect=True)
            vals=list(map(int,get(w/'domain',shared('active',lib),shared('shadow',alt)).split()))
            assert vals==[14553088,6918445]
            proof['guard']=vals
            proof['shadow_assembly']=sha(out);proof['shadow_member']=sha(member)
    save('assembly-control',proof)
    pairs={c:compare_elf(w/(c+'-active'),w/(c+'-shadow'))for c in ('score','api','foreign','att')}
    assert all(v['layout_identical'] and v['only_fallback_branch_and_build_id']for v in pairs.values()),pairs
    save('client-coordinate-proof',pairs)
    reports={}
    for stage in stages:
        exe=w/('score-'+stage);spans={}
        for k,(mode,raw,idx,bits)in cases.items():
            if mode:continue
            audit=get(exe,'audit','0','1',raw,idx,bits);rows=[list(map(int,line.split()))for line in audit.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5]for z in rows)
            spans[k]=[hashlib.sha256(audit.encode()).hexdigest(),len(rows),sum(z[4]for z in rows)]
        assert not reports or reports['base']==spans
        reports[stage]=spans
    save('images',dict(stages=images,spans=reports))

    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    import public_clients
    public_clients.compare(w,cases,save,stages)
    from foreign_program import compare
    compare(r,w,save)
    target=FixedProgram(w,'score',save);affinity=['setarch',platform.machine(),'-R'];cycles={}
    for case,(mode,f,index,bits)in cases.items():
        engines=('capstone','private','iced','fast')if mode else ('capstone','private','iced')
        tags=[(stage,engine,copy)for stage in stages for engine in engines for copy in ('','-copy')]
        def visit(tag,n):
            stage,engine,copy=tag;exe=target.select(stage+copy)
            return list(map(int,get(*affinity,exe,engine,str(mode),str(n),f,index,bits).split()))
        once={t:visit(t,1) for t in tags}
        assert len({tuple(s[2:5])for s in once.values()})==1
        reps=max(1,math.ceil(5e6/min(v[0]for v in once.values())))
        digests={t:visit(t,reps)[2:]for t in tags}
        expected={}
        if mode:
            for engine in ('capstone','private','bulk'):
                expected[engine]=list(map(int,get(w/'reference',engine,str(mode),str(reps),f,index,bits).split()))[2:]
            assert expected['capstone']==expected['bulk'],(case,expected)
        else:
            # The text-enabled bulk record retains the floating and integer compare families.
            # Suppress the text checksum only in this untimed scan reference.
            typed=list(map(int,get(w/'reference','bulk',str(mode),str(reps),f,index,bits).split()))[2:]
            expected={k:typed for k in ('bulk','capstone','private')}
        for stage,engine,copy in tags:
            want=digests['base',engine,'']
            assert digests[stage,engine,copy]==want,(case,stage,engine,digests[stage,engine,copy],want)
        save('oracle-'+case.replace('/','-'),dict(bulk=expected,checks={stage+'/'+engine:digests[stage,engine,'']for stage in stages for engine in engines}))
        rng=random.Random('three linked subjects '+case);blocks=[]
        for _ in range(17):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                sample=visit(t,reps);assert sample[2:]==digests[t] and min(sample[:2])>0
                count=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);count[0]+=sample[0];count[1]+=sample[1]
            blocks.append(block)
        cycles[case]=dict(reps=reps,checks={t[0]+'/'+t[1]+t[2]:v for t,v in digests.items()},blocks=blocks);save('timings',cycles)
    target=FixedProgram(w,'att',save);reports={}
    for name in ('openssl-ifma','openssl-expanded','putty-32-0.85','putty-complete','libmvec-amd64'):
        for detail in (1,2):
            mode,f,index,bits=cases[name+'/'+str(detail)]
            tags=[(stage,engine,copy)for stage in stages for engine in ('private','capstone') for copy in ('','-copy')]
            once={t:visit(t,1) for t in tags};assert len({tuple(s[2:]) for s in once.values()})==1
            reps=max(1,math.ceil(9e6/min(v[0]for v in once.values())));digests={t:visit(t,reps)[2:]for t in tags}
            assert len({tuple(v)for v in digests.values()})==1
            seed='AT&T linked programs '+name+str(detail)+' '+os.environ.get('RUNNER_NAME',platform.node())+' '+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);save('att-seed-'+name+'-'+str(detail),seed);blocks=[]
            for _ in range(23):
                rng.shuffle(tags);block={}
                for t in tags+tags[::-1]:
                    v=visit(t,reps);assert v[2:]==digests[t]
                    sums=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);sums[0]+=v[0];sums[1]+=v[1]
                blocks.append(block)
            reports[name+'/'+str(detail)]=dict(reps=reps,checksum=next(iter(digests.values())),blocks=blocks);save('att-timings',reports)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))

