from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from writer_layout import capture
from census import inputs
from pathlib import Path
import hashlib,json,math,os,platform,random,re,shlex,shutil,subprocess as sp

SYMBOL='X86_ATT_appendRegister'
SECTION='.cs_x86_att_register_text'
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a,**kw):sp.run(a,check=True,**kw)
def projection(path):
    with path.open('rb') as f:
        elf=ELFFile(f);sym=elf.get_section_by_name('.symtab')
        functions=sorted((s.name,int(s['st_value']),int(s['st_size'])) for s in sym.iter_symbols() if s['st_info']['type']=='STT_FUNC' and s.name!=SYMBOL and isinstance(s['st_shndx'],int))
        sections=[(s.name,s['sh_addr'],s['sh_size']) for s in elf.iter_sections() if s['sh_flags']&2]
        helper,=sym.get_symbol_by_name(SYMBOL)
        return dict(functions=hashlib.sha256(repr(functions).encode()).hexdigest(),function_count=len(functions),sections=sections,helper=[int(helper['st_value']),int(helper['st_size'])])
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    read=lambda p:json.loads(p.read_bytes());src=read(r/'source.json');known=read(r/'known-images.json')
    assert platform.machine()=='x86_64'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    def link(stage,archive):
        for stem,obj in [('att','att.o'),('score','driver.o')]:
            exe=w/(stem+'-'+stage)
            run('clang++',w/obj,archive,ice,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
    images={}
    stages=('base','writer','indexed','combined')
    for tag in stages:
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch)==src[tag]['sha256'];run('git','-C',base,'read-tree','--reset','-u',src['base']['tree'])
            run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        link(tag,lib);im={stem:sha(w/(stem+'-'+tag)) for stem in ('att','score')};im['archive']=sha(lib)
        if tag=='base':assert all(im[k]==known[k] for k in ('att','score','archive'))
        names=get('ar','t',lib).splitlines();members={k:hashlib.sha256(sp.check_output(['ar','p',lib,k])).hexdigest() for k in names}
        if tag=='base':ref=members
        diff=sorted(k for k in names if ref[k]!=members[k])
        want=(['X86ATTRegisterOutput.c.o'] if tag in ('writer','combined') else [])+(['X86Vex3MemoryOutput.c.o'] if tag in ('indexed','combined') else [])
        assert set(ref)==set(members) and diff==sorted(want),(tag,diff,want)
        im['changed']=diff;im['layout']={stem:projection(w/(stem+'-'+tag))['helper'] for stem in ('att','score')}
        dis=get('objdump','-d','--disassemble='+SYMBOL,w/('att-'+tag));assert (('strlen@' in dis) and ('memcpy@' in dis))==(tag in ('base','indexed')),(tag,dis)
        im['disassembly']=dis;images[tag]=im;save('images',images)
        if tag in ('base','writer'):
            commands=read(build/'compile_commands.json');cmd,=[c for c in commands if Path(c['file']).name=='X86ATTInstPrinter.c'];args=shlex.split(cmd['command']);args=args[:args.index('-o')]
            regs=(base/'arch/X86/X86GenRegisterName.inc').read_text();num=len([v for v in re.search(r'RegAsmOffset\[\]\s*=\s*\{([^}]+)\}',regs)[1].split(',') if v.strip()])
            exe=w/('verify-'+tag);run(*args,'-I',base,'-DLEGACY_REGS='+str(num),r/'register-stream.c',lib,'-lm','-o',exe,cwd=cmd['directory'])
            res=json.loads(get(exe));assert res=={'names':340,'states':11206400,'callbacks':4169760};save('stream-'+tag,res)
    bios,index=inputs(w)
    for mode in (0,1,2):cases['cpython-pe32/'+str(mode)]=(mode,bios,index,'32')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    paths={s:FixedProgram(w,s,save) for s in ('att','score')}
    timed={}
    def measure(stem,eng,sample,mode):
        _,data,indices,bits=cases[sample+'/'+str(mode)];key='/'.join((stem,eng,sample,str(mode)))
        labels=[k+c for k in stages for c in ('','-copy')]
        def visit(k,n):
            return list(map(int,get('setarch','x86_64','-R',paths[stem].select(k),eng,str(mode),str(n),data,indices,bits).split()))
        reps=max(1,math.ceil(7e6/visit('base',1)[0]));expected=visit('base',reps)[2:]
        assert all(visit(k,reps)[2:]==expected for k in labels)
        rng=random.Random(os.environ['GITHUB_RUN_ID']+platform.node()+key);blocks=[]
        for _ in range(19):
            rng.shuffle(labels);block={}
            for k in labels+labels[::-1]:
                v=visit(k,reps);assert min(v[:2])>0 and v[2:]==expected
                q=block.setdefault(k,[0,0]);q[0]+=v[0];q[1]+=v[1]
            blocks.append(block)
        timed[key]=dict(reps=reps,blocks=blocks,expected=expected);save('timings',timed)
    for sample in ('putty-32-0.85','cpython-pe32','libmvec-amd64','openssl-ifma','libssl3t64-i386','jpeg-avx2-i386'):
        for mode in (1,2):
            for engine in ('private','capstone'):measure('att',engine,sample,mode)
    for sample in ('putty-32-0.85','openssl-ifma','cpython-pe32','libmvec-amd64'):
        for mode in range(3):measure('score','private',sample,mode)
    assert len(timed)==36
    save('complete',dict(complete=True,source=src,isa=platform.machine(),cases=len(timed),cpu=json.loads(get('lscpu','-J'))))

