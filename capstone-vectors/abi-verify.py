from pathlib import Path
import hashlib,json,os,platform,shlex,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';e=r.parent/'evidence';e.mkdir(exist_ok=True);spec=json.loads((r/'source.json').read_bytes());w=Path(tempfile.mkdtemp());isa=platform.machine();gcc=os.environ['CC'];want=(r/'abi-expected.txt').read_text().splitlines()
def get(*a,**kw):return sp.check_output(a,text=True,**kw).strip()
def run(*a,**kw):sp.run(a,check=True,**kw)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(n,v):(e/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def configure(label,compiler,arches,flags):
    dest=w/label;run('cmake','-S',src,'-B',dest,'-G','Ninja','-DCMAKE_C_COMPILER='+compiler,'-DCMAKE_BUILD_TYPE='+('Debug' if label=='debug' else 'Release'),'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',*['-DCAPSTONE_'+k+'_SUPPORT=ON' for k in arches],*flags)
    return dest
def obj(b):
    commands=json.loads((b/'compile_commands.json').read_bytes());rows=[c for c in commands if Path(c['file']).name=='X86ATTInstPrinter.c'];assert len(rows)<=1,rows
    if not rows:return {'compiled': False}
    cmd=shlex.split(rows[0]['command']);out=Path(rows[0]['directory'])/cmd[cmd.index('-o')+1];out.parent.mkdir(exist_ok=True,parents=True);run(*cmd,cwd=rows[0]['directory']);copy=w/'stripped.o';run('objcopy','--strip-debug','--remove-section=.comment',out,copy)
    text=w/'text';result=sp.run(['objcopy','--dump-section','.text='+str(text),out,w/'sections.o'],capture_output=True);assert result.returncode==0
    return {'compiled':True,'object':sha(out),'stripped':sha(copy),'text':sha(text) if text.is_file() else None,'flags':[v for v in cmd if v.startswith(('-DCAPSTONE_DIET','-DCAPSTONE_X86_ATT','-DX86_ATT','-DCAPSTONE_X86_REDUCE'))]}
def program(b,compiler,emulator):
    run('cmake','--build',b,'--target','capstone_static','--parallel','4');lib,=b.rglob('libcapstone.a');exe=w/(b.name+'-probe')
    run(compiler,'-O2','-std=gnu11','-I',src/'include',r/'abi-probe.c',lib,*(['-static'] if emulator else []),'-lm','-o',exe)
    out=get(*emulator,exe).splitlines();assert len(out)==len(want)==15
    exe=w/(b.name+'-domain');run(compiler,'-O2','-std=gnu11','-I',src/'include',r/'abi-domain.c',lib,*(['-static'] if emulator else []),'-lm','-o',exe)
    domain=list(map(int,get(*emulator,exe).split()));assert len(domain)==2 and domain[0]==395520 and (emulator or not domain[1]),domain
    return {'exhaustive':domain,'rows':out,'matches':[a==b for a,b in zip(out,want)],'archive':sha(lib),'executable':sha(exe)}
try:
    assert get('git','-C',src,'rev-parse','HEAD')==spec['base']['commit']
    six=('ARM','AARCH64','MIPS','PPC','X86','RISCV');bs={s:configure(s,gcc,six if s=='mixed' else ('X86',),opt) for s,opt in [('mixed',[]),('x86',[]),('diet',['-DCAPSTONE_BUILD_DIET=ON']),('reduce',['-DCAPSTONE_X86_REDUCE=ON']),('debug',[]),('noatt',['-DCAPSTONE_X86_ATT_DISABLE=ON'])]}
    ppc='powerpc-linux-gnu-gcc';cross=configure('powerpc',ppc,('X86',),['-DCMAKE_SYSTEM_NAME=Linux','-DCMAKE_SYSTEM_PROCESSOR=powerpc']) if isa=='x86_64' and gcc=='clang' else None
    evidence={};patch=r/'records.patch';assert sha(patch)==spec['records']['sha256']
    for tag in ('base','records'):
        if tag=='records':run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==spec[tag]['tree']
        evidence[tag]={'objects':{k:obj(v) for k,v in bs.items()},'native':program(bs['x86'],gcc,[])}
        assert all(evidence[tag]['native']['matches'])
        if cross:evidence[tag]['powerpc']=program(cross,ppc,['qemu-ppc'])
        save('verified-'+tag,evidence[tag])
    if cross:assert not all(evidence['base']['powerpc']['matches']) and all(evidence['records']['powerpc']['matches']),evidence
    if cross:assert evidence['base']['powerpc']['exhaustive'][1]>0 and evidence['records']['powerpc']['exhaustive']==[395520,0]
    save('complete',dict(complete=True,source=spec,isa=isa,cc=gcc,compiled=get(gcc,'--version').splitlines()[0],evidence=evidence))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

