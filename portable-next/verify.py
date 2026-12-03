from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,sys,tempfile,zlib
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
def run(*a):sp.run(a,check=True)
def save(n,v):(ev/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
spec=rd(r/'fixtures.json');packed=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/x86-text.zlib']);assert hashlib.sha256(packed).hexdigest()==spec['packed_sha256']
w=Path(tempfile.mkdtemp());results={}
eligible=profile=='clang' and host=='x86_64' and sys.platform.startswith('linux')
cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
def clients(directory,kind,sample):
    answers={}
    for inputfile,name in [('prefix-contract.c','prefix'),('x86-records.c','real')]:
        if os.name=='nt':
            folder=directory if kind=='shared' else w
            exe=folder/(name+'-'+kind+'.exe')
            runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (directory/'CMakeCache.txt').read_text() else '/MD'
            library=directory/('capstone_static.lib' if kind=='static' else 'capstone.lib')
            run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/inputfile,library,'/Fo:'+str(w/(name+'.obj')),'/Fe:'+str(exe))
        else:
            exe=w/(name+'-'+kind)
            library=directory/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
            run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',r/inputfile,library,'-lm','-Wl,-rpath,'+str(directory),'-o',exe)
        out=get(exe,*([sample] if name=='real' else []))
        if name=='real':
            values=list(map(int,out.split()));assert values[0]>70000 and min(values[:3])>0
            answers[name]=values
        else:answers[name]=True
    return answers
try:
    sample=w/'real-functions';sample.write_bytes(zlib.decompress(packed));assert hashlib.sha256(sample.read_bytes()).hexdigest()==spec['sha256']
    for tag,z in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert hashlib.sha256(patch).hexdigest()==z['sha256'] and get('git','-C',src,'write-tree')==z['from_tree']
        sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==z['tree']
        for checker in ('suite/synctools/x86_operand_specializations.py','suite/synctools/operand_writeback.py'):
            run(sys.executable,'-B',src/checker,'--check')
        current={}
        for shape in (('solo','mixed-static') if eligible else ('solo',)):
            b=w/shape;static=shape=='mixed-static';archs=['X86','ARM','AARCH64','PPC','MIPS','RISCV'] if static else ['X86']
            run('cmake','-G','Ninja','-S',src,'-B',b,*cache,'-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS='+('OFF' if static else 'ON'),'-DCAPSTONE_BUILD_CSTEST=ON',*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json');active=[Path(c['file']).name for c in cmds if 'X86_VEX3_SIGN_MASK_RECORD' in c['command']]
            assert active==(['X86VexRegisterImmediate.c'] if static else []),(active,profile,host,shape)
            registry=json.loads(get('ctest','--test-dir',b,'--show-only=json-v1'))
            tests=sorted({'x86_vex_legacy_prefix','x86_reg_access','text_option','x86_vex_ifma'}&{t['name'][5:] for t in registry['tests'] if t['name'].startswith('unit_')})
            assert 'x86_vex_legacy_prefix' in tests
            run('cmake','--build',b,'--parallel','4','--target','capstone_static',*([] if static else ['capstone_shared']),*tests)
            out=get('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(tests)+')$');assert '100% tests passed' in out
            answers={kind:clients(b,kind,sample) for kind in (('static',) if static else ('static','shared'))}
            assert all(z==answers['static'] for z in answers.values())
            if tag=='records':assert answers==results['base'][shape]['answers']
            current[shape]=dict(active=bool(active),units=tests,answers=answers)
        results[tag]=current;save('verified-'+tag,current)
    save('complete',dict(complete=True,source=manifest,profile=profile,host=host,eligible=eligible,rows=results))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))
