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
    stages=('base','word','width')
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
        want=[] if tag=='base' else ['X86Vex32Output.c.o']
        assert diff==want,(tag,diff)
        commands=read(build/'compile_commands.json')
        active=[Path(x['file']).name for x in commands if 'X86_I386_REGISTER_TARGET_TEXT' in x['command']]
        assert active==([] if tag=='base' else ['X86Vex32Output.c'])
        dis=get('objdump','-dw','--disassemble=tryOutput32',w/('score-'+tag))
        im.update(changed=diff,assembly_sha256=hashlib.sha256(dis.encode()).hexdigest())
        save('relative-asm-'+tag,dis);images[tag]=im;save('images',images)
        module=w/(tag+'.so');run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export-fixed.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',module)
        if tag=='base':run('clang++','-O2','-std=c++17','-I',r,'-I',base/'include',r/'relative.cpp','-ldl','-o',w/'guard-relative')
        for route in (0,1):
            record=get(w/'guard-relative',w/'base.so',module,str(route)).splitlines()[-1].split();assert record==['total','2931552','0','1729920'],(tag,route,record)
    import static_pe32,struct,zipfile
    from io import BytesIO
    package=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',static_pe32.URL]);assert hashlib.sha256(package).hexdigest()==static_pe32.PACKAGE
    faces={}
    with zipfile.ZipFile(BytesIO(package)) as z:
        for label,(member,digest,length,section) in static_pe32.FILES.items():
            raw=z.read(member);assert hashlib.sha256(raw).hexdigest()==digest;pe=struct.unpack_from('<I',raw,0x3c)[0];opt=pe+24;off=opt+struct.unpack_from('<H',raw,pe+20)[0];n=struct.unpack_from('<H',raw,pe+6)[0];pos,=[i for i in range(off,off+n*40,40) if raw[i:i+8].rstrip(bytes(1))==b'.text'];vs,rva,rs,a=struct.unpack_from('<4I',raw,pos+8);code=raw[a:a+min(vs,rs)];assert len(code)==length and hashlib.sha256(code).hexdigest()==section
            f=w/(label+'.bin');f.write_bytes(code);ix=w/(label+'.tsv');ip=rva+struct.unpack_from('<I',raw,opt+28)[0];ix.write_text(f'0 {length} {ip}\n')
            audit=get(w/'score-base','audit','0','1',f,ix,'32')
            assert all(get(w/('score-'+n),'audit','0','1',f,ix,'32')==audit for n in stages)
            faces[label]=dict(bytes=length,sha256=section,address=ip,audit=audit)
            for mode in (0,1,2):cases[label+'/'+str(mode)]=(mode,f,ix,'32')
    save('complete-pe32',faces)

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
    for sample in ('cpython-pe32','sqlite-pe32','bzip2-pe32','lzma-pe32','putty-32-0.85','putty-complete','libmvec-amd64','openssl-ifma','libssl3t64-i386','jpeg-avx2-i386'):
        for mode in (1,2):measure('score','private',sample,mode)
    for sample in ('cpython-pe32','putty-32-0.85','putty-complete','jpeg-avx2-i386'):
        for mode in (1,2):measure('att','private',sample,mode)
    for sample in ('cpython-pe32','putty-32-0.85','libmvec-amd64'):measure('score','private',sample,0)
    assert len(timed)==31
    save('complete',dict(complete=True,source=src,isa=platform.machine(),cases=len(timed),cpu=json.loads(get('lscpu','-J'))))

