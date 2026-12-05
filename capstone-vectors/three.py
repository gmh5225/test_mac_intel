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
    run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o');symbols=['tryOutput32','X86_ATT_appendRegister','X86_ATT_printInst','SStream_concatUImm32','cs_disasm_iter'];layouts={};imgs={};pl=ref['sizes']
    after={'register_before':'.cs_x86_vex3_memory_text','register_after':'.cs_x86_att_register_text',
           'scalar_before':'.cs_x86_evex_output','scalar_after':'.cs_x86_i386_text',
           'memory_after':'.cs_x86_memory_fallback32_text','integer_before':'.cs_arm_imm12_prefix',
           'integer_after':'.cs_aarch64_prefixed_u32'}
    stages=['base',*after]
    for tag in stages:
        asm=w/(tag+'.S');args=[];z=[]
        if tag in after:z=[f'.section {after[tag]},"ax",@progbits','.zero 240']
        if z:
            z.append('.section .note.GNU-stack,"",@progbits');asm.write_text(chr(10).join(z)+chr(10));obj=w/(tag+'.o');run('clang','-c',asm,'-o',obj);args=[obj]
        exe=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,*args,'-o',exe);imgs[tag]=sha(exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as fd:
            elf=ELFFile(fd);sec={s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s['sh_flags']&2};syms={s.name:[s['st_value'],s['st_size']] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name in symbols}
        assert set(syms)==set(symbols);layouts[tag]=dict(symbols=syms,sections=sec)
    assert imgs['base']==ref['images']['entry']['att']
    for before,after_tag,key,changed in [('register_before','register_after','.cs_x86_att_register_text',{'X86_ATT_appendRegister'}),('scalar_before','scalar_after','.cs_x86_i386_text',{'tryOutput32'}),('scalar_after','memory_after','.cs_x86_memory_fallback32_text',set()),('integer_before','integer_after','.cs_aarch64_prefixed_u32',{'SStream_concatUImm32'})]:
        left=layouts[before];right=layouts[after_tag];ls=left['sections'];rs=right['sections']
        assert ls.keys()==rs.keys()
        changes={k for k in ls if ls[k][0]!=rs[k][0]}
        assert changes=={key} and ls[key][0]-rs[key][0]==240,(before,after_tag,changes,key)
        assert {k for k,v in left['symbols'].items() if v!=right['symbols'][k]}==changed
    save('layouts',layouts);save('images',imgs)
    fixed=FixedProgram(w,'att',save,stages);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});isa=platform.machine();out={}
    for name in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386'):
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
