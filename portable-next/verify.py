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
        row=list(map(int,get(exe).split()));assert len(row)==6 and row[0]==(21-row[3])*11*8*256*3 and 0<=row[1]<=row[0] and row[4]==21-row[3] and row[5]>0 and row[1]>0,(name,row)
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
            assert limits==(['X86MemoryFallback32.c'] if selected else []),(profile,shape,limits)
            routes=carries('X86_I386_ATT_PUBLIC_ITERATOR')
            assert routes==(['X86Vex32Output.c'] if selected and tag=='records' else []),(profile,shape,routes)
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            z=measure(b,kind)
            if tag!='base':assert z==results['base'][shape]['records'],(shape,z,results['base'][shape]['records'])
            import shlex
            signatures={}
            for filename in ('X86MemoryFallback32.c','X86Vex32Output.c'):
                found=[c for c in cmds if Path(c['file']).name==filename]
                if not found or os.name=='nt':continue
                assert len(found)==1
                command=shlex.split(found[0]['command'])
                obj=Path(found[0]['directory'])/command[command.index('-o')+1]
                if linux:
                    dest=w/'sections.o'
                    run('objcopy','--strip-debug','--remove-section=.comment',obj,dest)
                    signatures[filename]=sha(dest.read_bytes())
                elif config=='Release':signatures[filename]=sha(obj.read_bytes())
            if tag!='base':
                orig=results['base'][shape]['signatures']
                assert set(orig)==set(signatures)
                for filename,digest in signatures.items():
                    changed=selected and (filename=='X86MemoryFallback32.c' or tag=='records')
                    assert (digest!=orig[filename])==changed,(shape,tag,filename,changed)
                if tag=='records' and 'X86MemoryFallback32.c' in signatures:
                    assert signatures['X86MemoryFallback32.c']==results['entry'][shape]['signatures']['X86MemoryFallback32.c']
            rows[shape]=dict(signatures=signatures,selected=selected,records=z,flags=flags,storage=storage,active=active,printer_modes=True);save("partial-"+tag,rows)
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
