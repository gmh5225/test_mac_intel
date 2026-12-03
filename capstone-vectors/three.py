from pathlib import Path
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    source=json.loads((r/'source.json').read_bytes());stages=('base','records');images={}
    b=w/'arm-single'
    for tag in stages:
        if tag=='records':run('git','-C',base,'apply','--index',r/'records.patch')
        assert get('git','-C',base,'write-tree')==source[tag]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        mixed_sha=sha(lib)
        assert mixed_sha==json.loads((r/'mixed-archives.json').read_bytes())[platform.machine()],(tag,mixed_sha)
        save('mixed-'+tag,dict(archive=mixed_sha))
        run('cmake','-G','Ninja','-S',base,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF')
        run('cmake','--build',b,'--target','capstone_static','--parallel','4')
        arch,=b.rglob('libcapstone.a');members=get('ar','t',arch).splitlines()
        assert 'ARMDisassembler.c.o' in members and not any(x in ('X86Module.c.o','AArch64Module.c.o') for x in members)
        objs={n:hashlib.sha256(sp.check_output(['ar','p',arch,n])).hexdigest() for n in members}
        if tag=='base':previous=objs
        else:assert set(objs)==set(previous) and {n for n in objs if objs[n]!=previous[n]}==({'ARMDisassembler.c.o'} if platform.machine()=='x86_64' else set())
        images[tag]={'archive':sha(arch),'members':members}
        for driver,stem in [('thumb.cpp','thumb'),('split-timing.cpp','foreign')]:
            exe=w/(stem+'-'+tag);run('clang++','-O3','-std=c++17','-I',base/'include',r/driver,arch,'-lm','-o',exe);shutil.copy2(exe,w/(exe.name+'-copy'));images[tag][stem]=sha(exe)
    expected=json.loads((r/'standalone-images.json').read_bytes())[platform.machine()]
    assert images==expected,(platform.machine(),images,expected)
    save('images',images);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    import thumb_program
    thumb_program.compare(r,w,save)
    spec=next(s for s in json.loads((r/'training.json').read_bytes()) if s['arch']=='arm')
    deb=w/'arm-coreutils.deb';run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',spec['url'],'-o',deb);assert sha(deb)==spec['package_sha256']
    samples={};timings={};fixed=FixedProgram(w,'foreign',save);tags=[tag+extra for tag in stages for extra in ('','-copy')]
    for name in ('ls','cat','cp','sort'):
        file=deb_binary(deb,name);elf=ELFFile(io.BytesIO(file));sec=elf.get_section_by_name('.text');assert elf.header['e_machine']=='EM_ARM'
        path=w/('arm-'+name+'.text');path.write_bytes(sec.data());addr=sec['sh_addr'];samples[name]=dict(package=sha(deb),executable=hashlib.sha256(file).hexdigest(),size=path.stat().st_size,text=sha(path),address=addr)
        for style in range(3):
            key=name+'/'+str(style)
            def visit(tag,n):return list(map(int,get('setarch',platform.machine(),'-R',fixed.select(tag),'arm',path,str(style),str(n),str(addr)).split()))
            one=visit('base',1);n=max(1,math.ceil(10e6/one[0]));truth=visit('base',n)[2:];assert one[2]>0
            assert all(visit(tag,1)[2:]==one[2:] for tag in tags)
            rng=random.Random(os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']+key);blocks=[]
            for _ in range(17):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    val=visit(tag,n);assert min(val[:2])>0 and val[2:]==truth
                    v=block.setdefault(tag,[0,0]);v[0]+=val[0];v[1]+=val[1]
                blocks.append(block)
            timings[key]=dict(one=one[2:],reps=n,blocks=blocks);save('arm-times',timings)
    save('complete',dict(complete=True,isa=platform.machine(),source=source,images=images,fixtures=samples,cases=len(timings)))
