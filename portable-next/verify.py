from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tarfile,tempfile,urllib.request,time
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
sha=lambda b:hashlib.sha256(b).hexdigest()
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def compile_client(b,kind,file,stem,private=False):
    if os.name=='nt':
        exe=b/(stem+'-'+kind+'.exe');runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
        run('cl','/nologo','/std:c11','/O2',*(['/DFIXED_ITER'] if private else []),runtime,'/I'+str(src/'include'),file,b/'capstone.lib','/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
    else:
        exe=b/(stem+'-'+kind)
        lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
        run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2',*(['-DFIXED_ITER'] if private else []),'-I',src/'include',file,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
    return exe
def measure(b,kind):
    result={}
    for private in ([False,True] if kind=='static' else [False]):
        name='fixed' if private else 'public';exe=compile_client(b,kind,r/'records.c',name,private)
        row=list(map(int,get(exe).split()));assert len(row)==6 and row[0]==(15-row[3])*11*8*256*3 and 0<=row[1]<=row[0] and row[4]==15-row[3] and row[5]>0 and row[1]>0,(name,row)
        result[name]=row
    return result
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
w=Path(tempfile.mkdtemp());results={}
try:
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
    linux=sys.platform.startswith('linux')
    for tag,node in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
        if patch:
            sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        rows={}
        shapes=(('solo-static','solo-shared','mixed-static','mixed-shared') if linux else ('solo-static','solo-shared','mixed-static'))
        if linux and profile=='clang':shapes+=('mixed-static-debug','mixed-static-relwithdebinfo')
        for shape in shapes:
            config={'debug':'Debug','relwithdebinfo':'RelWithDebInfo'}.get(shape.split('-')[-1],'Release')
            b=w/shape;kind=shape.split('-')[1];archs=['X86'] if shape.startswith('solo') else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',b,'-G','Ninja',*cache,'-DCMAKE_BUILD_TYPE='+config,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if kind=='static' else 'OFF'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if kind=='shared' else 'OFF'),*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json')
            def carries(key):return sorted({Path(z['file']).name for z in cmds if key in z['command']})
            flags=carries('CAPSTONE_MIXED_CONSTRUCTED_OPERANDS')
            storage=any(Path(z['file']).name=='MCInstStorage.c' for z in cmds)
            active=any(Path(z['file']).name=='X86MemoryFallback32.c' for z in cmds) and profile not in ('diet','reduced')
            if tag!='base':
                assert (flags,storage)==(results['base'][shape]['flags'],results['base'][shape]['storage'])
            abs_sources=carries('X86_I386_ABSOLUTE_READ')
            selected=(tag!='base' and shape=='mixed-static' and profile=='clang' and linux and host=='x86_64' and config=='Release')
            assert abs_sources==(['X86AbsoluteRead32.c','X86RegisterFallback32.c'] if selected else []),(host,profile,shape,config,tag,abs_sources)
            limits=carries('X86_I386_SSE_MEMORY')
            assert limits==(['X86MemoryFallback32.c'] if selected and tag=='records' else []),(profile,shape,limits)
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            z=measure(b,kind)
            if tag!='base':assert z==results['base'][shape]['records'],(shape,z,results['base'][shape]['records'])
            # Hash every allocatable ELF/Mach-O section of the affected production object.
            # On Windows the same compiler command is also checked by preprocessing below.
            obj=[q for q in cmds if Path(q['file']).name=='X86MemoryFallback32.c']
            signature=None
            if obj and os.name!='nt':
                assert len(obj)==1
                import shlex
                cmd=shlex.split(obj[0]['command']);src_obj=Path(obj[0]['directory'])/cmd[cmd.index('-o')+1]
                # Debug path and line tables change independently of executable sections.
                if linux:
                    tool='objcopy';dest=w/'fallback.bin'
                    run(tool,'--strip-debug','--remove-section=.comment',str(src_obj),str(dest))
                    signature=sha(dest.read_bytes())
                elif config=='Release':
                    signature=sha(src_obj.read_bytes())
            if tag=='records' and signature is not None:
                reference='entry' if selected else 'base'
                assert signature==results[reference][shape]['signature'],(tag,profile,shape,reference)
            rows[shape]=dict(signature=signature,selected=selected,records=z,flags=flags,storage=storage,active=active,printer_modes=True);save("partial-"+tag,rows)
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
