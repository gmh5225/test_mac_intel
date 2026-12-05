from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    src=rd(r/'source.json');ref=rd(r/'placement-reference.json');rev=src['entry'];patch=r/'entry.patch';assert sha(patch)==rev['sha256']
    run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4');assert get('git','-C',base,'write-tree')==rev['tree'] and sha(lib)==ref['images']['entry']['archive']
    run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o');symbols=['tryOutput32','X86_ATT_appendRegister','X86_ATT_printInst','SStream_concatUImm32','cs_disasm_iter'];layouts={};imgs={};pl=ref['sizes'];stages=['base','code','data','both']
    for tag in stages:
        asm=w/(tag+'.S');args=[];z=[]
        for kind,key,attrs in [('code','.cs_x86_plain_evex_text','ax'),('data','.cs_x86_plain_evex_rodata','a')]:
            before,after=pl[key]
            if tag in (kind,'both'):z.extend([f'.section {key},"{attrs}",@progbits',f'.zero {after-before}'])
        if z:
            z.append('.section .note.GNU-stack,"",@progbits');asm.write_text(chr(10).join(z)+chr(10));obj=w/(tag+'.o');run('clang','-c',asm,'-o',obj);args=[obj]
        exe=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,*args,'-o',exe);imgs[tag]=sha(exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as fd:
            elf=ELFFile(fd);sec={s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s['sh_flags']&2};syms={s.name:[s['st_value'],s['st_size']] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name in symbols}
        assert set(syms)==set(symbols);layouts[tag]=dict(symbols=syms,sections=sec)
    assert imgs['base']==ref['images']['entry']['att']
    for tag in stages:
        s=layouts[tag]['sections'];b=layouts['base']['sections'];t=layouts[tag]['symbols'];u=layouts['base']['symbols'];dx=pl['.cs_x86_plain_evex_text'][1]-pl['.cs_x86_plain_evex_text'][0] if tag in ('code','both') else 0;dr=pl['.cs_x86_plain_evex_rodata'][1]-pl['.cs_x86_plain_evex_rodata'][0] if tag in ('data','both') else 0
        assert t['tryOutput32'][0]-u['tryOutput32'][0]==t['X86_ATT_appendRegister'][0]-u['X86_ATT_appendRegister'][0]==dx
        assert s['.cs_x86_i386_rodata'][0]-b['.cs_x86_i386_rodata'][0]==dr
    save('layouts',layouts);save('images',imgs)
    fixed=FixedProgram(w,'att',save,stages);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});isa=platform.machine();out={}
    for name in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64'):
        for mode in (1,2):
            _,f,ix,bits=cases[name+'/'+str(mode)];tags=[t+c for t in stages for c in ('','-copy')]
            def visit(t,n):return list(map(int,get('setarch',isa,'-R',fixed.select(t),'private',str(mode),str(n),f,ix,bits).split()))
            first={t:visit(t,1) for t in tags};assert len(set(tuple(z[2:]) for z in first.values()))==1
            reps=max(1,math.ceil(18e6/min(z[0] for z in first.values())));want=visit(tags[0],reps)[2:];key=name+'/'+str(mode);rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
            for _ in range(23):
                rng.shuffle(tags);z={}
                for t in tags+tags[::-1]:
                    v=visit(t,reps);assert v[2:]==want and min(v[:2])>0;slots=z.setdefault(t,[0,0]);slots[0]+=v[0];slots[1]+=v[1]
                blocks.append(z)
            out[key]=dict(blocks=blocks,domain=want,reps=reps);save('timings',out)
    save('complete',dict(complete=True,source=src,workloads=len(out),images=imgs))
