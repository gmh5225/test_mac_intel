from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tarfile,tempfile,urllib.request,time
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
sha=lambda b:hashlib.sha256(b).hexdigest()
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def sample():
    import zlib
    spec=rd(r/'fixtures.json');packed=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/x86-text.zlib'])
    assert sha(packed)==spec['packed_sha256']
    raw=zlib.decompress(packed);assert sha(raw)==spec['sha256']
    return raw
def compile_client(b,kind,file,stem):
    if os.name=='nt':
        exe=b/(stem+'-'+kind+'.exe');runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
        run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),file,b/'capstone.lib','/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
    else:
        exe=b/(stem+'-'+kind)
        lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
        run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',file,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
    return exe
def measure(b,kind):
    for stem,file in [('prefix',r/'prefix-contract.c'),('options',r/'option-contract.c'),('access',src/'tests/unit/x86_reg_access.c')]:
        run(compile_client(b,kind,file,stem))
    exe=compile_client(b,kind,r/'x86-records.c','real')
    rows=list(map(int,get(exe,w/'cat.text').split()))
    assert rows[0]>70000 and min(rows[:3])>0
    return rows
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
w=Path(tempfile.mkdtemp());results={}
try:
    (w/'cat.text').write_bytes(sample())
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
    linux=sys.platform.startswith('linux')
    for tag,node in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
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
            owners=sorted({Path(row['file']).name for row in cmds if Path(row['file']).name in ('X86VectorFallback64.c','X86Vex3MemoryOutput.c')})
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            z=measure(b,kind)
            if tag!='base':assert z==results['base'][shape]['records'],(shape,z,results['base'][shape]['records'])
            vector=list(map(int,get(compile_client(b,kind,r/'vector-contract.c','vector')).split()))
            assert len(vector)==3 and vector[0]>400 and 0<=vector[1]<=vector[0] and vector[2]
            if tag!='base':assert vector==results['base'][shape]['vector']
            defs=[key for key in ['X86_OPTIONAL_FULL_RECORD','X86_OPTIONAL_ITER_RECORD'] if any(key in row['command'] for row in cmds)]
            if defs:
                expected={'full':['X86_OPTIONAL_FULL_RECORD'],'iter':['X86_OPTIONAL_ITER_RECORD']}
                assert defs==expected.get(tag) and shape=='mixed-static' and profile=='clang' and host=='x86_64' and sys.platform.startswith('linux'),(tag,shape,host,profile,defs)
            rows[shape]=dict(records=z,source_units=owners,vector=vector,definitions=defs);save("partial-"+tag,rows)
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
