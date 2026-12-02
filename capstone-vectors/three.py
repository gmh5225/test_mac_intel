from pathlib import Path
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    source=json.loads((r/'source.json').read_bytes());stages=tuple(source);prev=None;images={};layouts={}
    from writer_layout import capture
    for stage in stages:
        if prev is not None:
            run('git','-C',base,'apply','--reverse','--index',prev)
        assert get('git','-C',base,'write-tree')==source['base']['tree']
        if stage!='base':
            prev=r/(stage+'.patch');assert sha(prev)==source[stage]['sha256'];run('git','-C',base,'apply','--index',prev)
        assert get('git','-C',base,'write-tree')==source[stage]['tree'];run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        bins={}
        for stem in ('foreign','score'):
            out=w/(stem+'-'+stage)
            if stem=='score':run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',out)
            else:run('clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',lib,*flags,'-o',out)
            shutil.copyfile(out,w/(stem+'-'+stage+'-copy'));bins[stem]=sha(out);layouts[stem+'/'+stage]=capture(out)
        for test in ('narrow','boundaries','custom'):
            run('clang','-O2','-I',base/'include',r/(test+'.c'),lib,'-o',w/'test');run(w/'test')
        from domain import measure
        measure(r,w,base,build,lib,stage,cases,save)
        members={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        delta=[] if stage=='base' else [n for n,digest in members.items() if images['base']['objects'][n]!=digest];assert set(delta)<={'X86ATTInstPrinter.c.o'}
        images[stage]=dict(objects=members,archive=sha(lib),binaries=bins,changed_objects=delta)
        save('images',images);save('layouts',layouts)
    truth={};times={};itemlist=json.loads((r/'training.json').read_bytes());samples={}
    for item in itemlist:
        name=item['arch']
        if name not in ('ppc64el','riscv64','mips64el'):continue
        deb=w/(name+'.deb');run('curl','-fsSL','--retry','3','--max-time','120',item['url'],'-o',deb);assert sha(deb)==item['package_sha256']
        data=deb_binary(deb,'ls');deb.unlink();elf=ELFFile(io.BytesIO(data));sec=elf.get_section_by_name('.text');raw=w/(name+'.text');raw.write_bytes(sec.data());samples[name]=(raw,str(sec['sh_addr']))
    targets={stem:FixedProgram(w,stem,save)for stem in ('foreign','score')}
    panels=[('foreign',k+'/'+str(z),k,z,raw,addr) for k,(raw,addr) in samples.items() for z in ((0,2)if k!='mips64el' else (2,))]
    for k in ('putty-32-0.85/0','putty-32-0.85/1','putty-32-0.85/2','openssl-expanded/2','openssl-ifma/1','libmvec-amd64/2'):
        mode,raw,ix,bits=cases[k]
        for api in ('capstone','private'):
            panels.append(('score',api+'/'+k,api,mode,raw,(ix,bits)))
    for stem,name,api,mode,raw,extra in panels:
        key=stem+'/'+name
        def visit(tag,n):
            exe=targets[stem].select(tag)
            args=[api,raw,str(mode),str(n),extra] if stem=='foreign' else [api,str(mode),str(n),raw,*extra]
            return list(map(int,get('setarch',platform.machine(),'-R',exe,*args).split()))
        once=visit('base',1);assert min(once[:3])>0;n=max(1,math.ceil(10e6/once[0]));want=visit('base',n)[2:]
        tags=[s+c for s in stages for c in ('','-copy')];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ.get('RUNNER_NAME',platform.node()));blocks=[]
        for _ in range(17):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                v=visit(tag,n);assert v[2:]==want and min(v[:2])>0
                s=block.setdefault(tag,[0,0]);s[0]+=v[0];s[1]+=v[1]
            blocks.append(block)
        times[key]=dict(reps=n,blocks=blocks,truth=want);save('timings',times)
    save('complete',dict(complete=True,isa=platform.machine(),source=source,rows=len(times)))

