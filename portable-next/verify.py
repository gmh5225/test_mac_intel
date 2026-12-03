from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;repo=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);p=os.environ['SCAN_PROFILE'];manifest=json.loads((r/'source.json').read_bytes())
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a):sp.run(a,check=True)
def save(n,z):(ev/(n+'.json')).write_text(json.dumps(z,indent=2)+'\n')
assert get('git','-C',repo,'rev-parse','HEAD')==manifest['checkout']
w=Path(tempfile.mkdtemp());rows={};unit=['aarch64_postprocess','aarch64_scan'];flags=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF']
flags+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'])[p]
try:
    for tag,q in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert hashlib.sha256(patch).hexdigest()==q['sha256'] and get('git','-C',repo,'write-tree')==q['from_tree']
        sp.run(['git','-C',repo,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',repo,'write-tree')==q['tree']
        for command in ([sys.executable,'-B',repo/'suite/synctools/aarch64_postprocess.py','--check'],[sys.executable,'-B',repo/'tests/unit/test_aarch64_postprocess.py']):run(*command)
        rows[tag]={}
        for archs in ('mixed','aarch64'):
            b=w/archs;opts=flags+(['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','MIPS','PPC','X86','RISCV')] if archs=='mixed' else [])
            run('cmake','-G','Ninja','-S',repo,'-B',b,*opts)
            targets=['capstone_static','capstone_shared',*unit]
            yaml=p!='diet' and archs=='aarch64'
            if yaml:targets.append('cstest')
            run('cmake','--build',b,'--target',*targets,'--parallel','4')
            out=get('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_aarch64_(postprocess|scan|postprocess_generator|postprocess_newlines)$')
            assert '100% tests passed' in out and 'out of 4' in out,out
            y=[]
            if yaml:
                exe,=(f for f in b.rglob('cstest'+('.exe' if os.name=='nt' else '')) if f.is_file())
                for op in ('ldr','str'):
                    file=repo/('tests/MC/AArch64/SME/'+op+'.s.yaml');receipt=get(exe,file)
                    assert 'All tests succeeded' in receipt and file.read_text().count('asm_text:')==12
                    y.append(hashlib.sha256(file.read_bytes()).hexdigest())
            digests={}
            for kind in ('static','shared'):
                if os.name=='nt':
                    exe=(b if kind=='shared' else w)/('client-'+archs+'-'+kind+'.exe')
                    runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
                    lib=b/('capstone_static.lib' if kind=='static' else 'capstone.lib')
                    run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(repo/'include'),r/'portable.c',lib,'/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
                else:
                    exe=w/('client-'+archs+'-'+kind);lib=b/('libcapstone.a' if kind=='static' else ('libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so'))
                    run('gcc' if p=='gcc' else 'clang','-std=c11','-O2','-I',repo/'include',r/'portable.c',lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
                digests[kind]=list(map(int,get(exe).split()))
                assert digests[kind][:2]==[196608,131072] and digests[kind][2]>=131072
            assert digests['static']==digests['shared']
            if tag!='base':assert rows['base'][archs]['digests']==digests
            rows[tag][archs]=dict(digests=digests,ctest=out.splitlines()[-3:],yaml=y)
        save('verified-'+tag,rows[tag])
    save('complete',dict(complete=True,source=manifest,rows=rows,profile=p))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))
