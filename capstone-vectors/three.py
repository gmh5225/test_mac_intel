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
    read=lambda p:json.loads(p.read_bytes());src=read(r/'source.json');known=read(r/'placement-reference.json')
    assert platform.machine()=='x86_64'
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    def link(stage,archive):
        for stem,obj in [('att','att.o'),('score','driver.o')]:
            exe=w/(stem+'-'+stage)
            run('clang++',w/obj,archive,ice,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
    observations={}
    for tag in ('base','records'):
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch)==src[tag]['sha256']
            run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        assert get('git','-C',base,'write-tree')==src[tag]['tree'] and sha(lib)==known[tag]['archive']
        link(tag,lib)
        assert all(sha(w/(stem+'-'+tag))==known[tag][stem] for stem in ('att','score'))
        orig=projection(w/('att-'+tag));offset=orig['helper'][0]%64
        assert offset==(16 if tag=='base' else 32),orig['helper']
        commands=read(build/'compile_commands.json');cmd,=[c for c in commands if Path(c['file']).name=='X86ATTRegisterOutput.c']
        args=shlex.split(cmd['command']);dst=w/'helper.s'
        args[args.index('-c')]='-S';args[args.index('-o')+1]=str(dst)
        run(*args,cwd=cmd['directory']);asm=dst.read_text()
        label=re.search(r'^X86_ATT_appendRegister:.*$',asm,re.M);end=re.search(r'^\s*\.cfi_endproc[^\n]*$',asm,re.M)
        assert label and end and label.start()<end.start() and asm.count('.cfi_endproc')==1
        libs={}
        for line in (16,32):
            start=(line-offset)%64;endpad=64-start;stage=tag+str(line)
            # Change only the position of the named symbol within a fixed-size slot.
            edited=asm[:label.start()]+f'\t.space {start},0x90\n'+asm[label.start():end.end()]+f'\n\t.space {endpad},0x90\n'+asm[end.end():]
            variant=w/(stage+'.s');variant.write_text(edited);obj=w/'X86ATTRegisterOutput.c.o'
            run('clang','-c',variant,'-o',obj)
            member=obj.name;arch=w/(stage+'.a');shutil.copyfile(lib,arch);run('ar','rD',arch,obj)
            assert get('ar','t',arch)==get('ar','t',lib) and sp.check_output(['ar','p',arch,member])==obj.read_bytes()
            link(stage,arch);arch.unlink()
            libs[stage]={stem:projection(w/(stem+'-'+stage)) for stem in ('att','score')}
            assert libs[stage]['att']['helper'][0]%64==line and libs[stage]['att']['helper'][1]==orig['helper'][1]
        for stem in ('att','score'):
            a,b=[libs[tag+str(n)][stem] for n in (16,32)]
            assert a['sections']==b['sections'] and a['functions']==b['functions'] and a['function_count']==b['function_count']>1000
            assert a['helper'][1]==b['helper'][1] and (b['helper'][0]-a['helper'][0])%64==16
        observations[tag]=dict(original=orig,slots=libs);save('placement',observations)
    bios,index=inputs(w)
    for mode in (0,1,2):cases['cpython-pe32/'+str(mode)]=(mode,bios,index,'32')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    stages=('base','records','base16','base32','records16','records32')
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
    for sample in ('putty-32-0.85','cpython-pe32','libmvec-amd64','openssl-ifma'):
        for mode in (1,2):
            for engine in ('private','capstone'):measure('att',engine,sample,mode)
    for sample in ('putty-32-0.85','openssl-ifma'):
        for mode in range(3):measure('score','private',sample,mode)
    assert len(timed)==22
    save('complete',dict(complete=True,source=src,isa=platform.machine(),cases=len(timed),cpu=json.loads(get('lscpu','-J'))))

