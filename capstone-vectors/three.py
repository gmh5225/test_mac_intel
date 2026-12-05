from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    src=rd(r/'source.json');refs=rd(r/'placement-reference.json');imgs={};layouts={}
    sections=['.cs_x86_plain_evex_text','.cs_x86_plain_evex_rodata']
    need=['tryOutput32','X86_ATT_appendRegister','SStream_concatUImm32','X86_disasmIterText','X86_getInstruction','cs_disasm_iter']
    asm=w/'placement.S';obj=w/'placement.o';z=[]
    for name,perms in zip(sections,('ax','a')):
        old,new=refs['sizes'][name];assert new>old;z.extend([f'.section {name},"{perms}",@progbits',f'.zero {new-old}'])
    z.append('.section .note.GNU-stack,"",@progbits');asm.write_text(chr(10).join(z)+chr(10));run('clang','-c',asm,'-o',obj)
    run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag,node in [('base','entry'),('entry',None),('records','records')]:
        if node:
            f=r/(node+'.patch');assert sha(f)==src[node]['sha256'];run('git','-C',base,'apply','--index',f);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        actual=node or 'entry';assert get('git','-C',base,'write-tree')==src[actual]['tree'] and sha(lib)==refs['images'][actual]['archive']
        imgs[tag]={};maps=layouts[tag]={}
        for stem,driver in [('att','att.o'),('score','driver.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/driver,lib,ice_lib,*flags,*([obj] if tag=='entry' else []),'-o',exe)
            imgs[tag][stem]=sha(exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
            if tag!='entry':assert imgs[tag][stem]==refs['images'][actual][stem]
            with exe.open('rb') as fd:
                elf=ELFFile(fd);allsec={s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s['sh_flags']&2};sym={}
                for x in elf.get_section_by_name('.symtab').iter_symbols():
                    if x.name in need:
                        sec=elf.get_section(x['st_shndx']);at=x['st_value']-sec['sh_addr'];n=x['st_size'];sym[x.name]=[x['st_value'],n,hashlib.sha256(sec.data()[at:at+n]).hexdigest()]
                assert set(sym)==set(need);maps[stem]=dict(sections=allsec,symbols=sym)
        save('images',imgs);save('layouts',layouts)
    for stem in ('att','score'):
        k=layouts['entry'][stem];v=layouts['records'][stem]
        assert all(k['sections'][s]==v['sections'][s] for s in sections)
        assert all(k['symbols'][s][:2]==v['symbols'][s][:2] for s in need)
        assert k['symbols']['tryOutput32']==v['symbols']['tryOutput32'] and k['symbols']['X86_ATT_appendRegister']==v['symbols']['X86_ATT_appendRegister']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});isa=platform.machine();assert isa=='x86_64'
    fixed={stem:FixedProgram(w,stem,save) for stem in ('score','att')};out={}
    for stem,names in [('att',['putty-32-0.85','jpeg-avx2-i386','libmvec-amd64']),('score',['putty-32-0.85','jpeg-avx2-i386','libmvec-amd64','libssl3t64-amd64'])]:
        for name in names:
            for mode in (1,2):
                _,f,ix,bits=cases[name+'/'+str(mode)];ts=[(t,c) for t in imgs for c in ('','-copy')]
                def visit(t,n):return list(map(int,get('setarch',isa,'-R',fixed[stem].select(''.join(t)),'private',str(mode),str(n),f,ix,bits).split()))
                first={t:visit(t,1) for t in ts};assert len(set(tuple(v[2:]) for v in first.values()))==1
                reps=max(1,math.ceil(14e6/min(v[0] for v in first.values())));ref=visit(ts[0],reps)[2:]
                key='/'.join((stem,name,str(mode)));rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
                for _ in range(19):
                    rng.shuffle(ts);z={}
                    for t in ts+ts[::-1]:
                        v=visit(t,reps);assert v[2:]==ref and min(v[:2])>0;slots=z.setdefault(''.join(t),[0,0]);slots[0]+=v[0];slots[1]+=v[1]
                    blocks.append(z)
                out[key]=dict(reps=reps,domain=ref,blocks=blocks);save('timings',out)
    save('complete',dict(complete=True,source=src,workloads=len(out),images=imgs))
