"""Build and run the public SME formatter regression with native compilers."""
from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
p=Path(__file__).resolve().parent;root=p.parent/'source';out=p.parent/'evidence';out.mkdir(exist_ok=True);info=json.loads((p/'source.json').read_bytes());checkout=info['checkout'];profile=os.environ['CHECK_PROFILE'];w=Path(tempfile.mkdtemp());z=dict(complete=False,profile=profile,machine=platform.machine(),system=platform.system(),source=info,checks={})
def cmd(*args,rc=0):
    v=sp.run(args,capture_output=True,text=True);log=v.stdout+v.stderr
    if v.returncode!=rc:raise RuntimeError((args[0],v.returncode,log[-2600:]))
    return log
try:
    assert cmd('git','-C',root,'rev-parse','HEAD').strip()==checkout
    for label in {'linux':['static','diet'],'sanitizer':['static','asan-ubsan'],'mac':['static','shared'],'windows':['static','diet']}[profile]:
        b=w/label;seen=z['checks'][label]={};share=label=='shared'
        for tag in (['old-format','shared','local'] if label=='static' else ['shared','local']):
            source=info['stages'][tag];name=tag+'.patch';blob=sp.check_output(['git','-C',p,'show','HEAD:portable-next/'+name])
            assert hashlib.sha256(blob).hexdigest()==source['sha256']
            sp.run(['git','-C',root,'apply','--cached','-'],input=blob,check=True)
            cmd('git','-C',root,'checkout-index','--force','--',*source['files']);assert not cmd('git','-C',root,'diff','--name-only').strip()
            assert cmd('git','-C',root,'write-tree').strip()==source['tree']
            flags=[]
            if label=='diet':flags+=['-DCAPSTONE_BUILD_DIET=ON']
            if label=='asan-ubsan':flags+=['-DCMAKE_C_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer','-DCMAKE_EXE_LINKER_FLAGS=-fsanitize=address,undefined']
            cmd('cmake','-G','Ninja','-S',root,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS='+('OFF' if share else 'ON'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if share else 'OFF'),'-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*flags)
            cmd('cmake','--build',b,'--target','aarch64_postprocess','aarch64_scan','--parallel','4')
            args=['ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_(aarch64_postprocess|aarch64_scan|aarch64_register_names_generator|aarch64_postprocess_generator|aarch64_postprocess_newlines)$']
            output=cmd(*args,rc=8 if tag=='old-format' else 0)
            if tag=='old-format':
                line=next(l for l in output.splitlines() if 'missing SME tile Za0h.b' in l)
                assert 'za0h.b' in line;seen[tag]=dict(negative_control=line)
            else:
                assert '100% tests passed' in output and 'out of 5' in output;seen[tag]=dict(tests=5)
            cmd('git','-C',root,'reset','--hard',checkout)
        shutil.rmtree(b)
    z['complete']=True
except BaseException as e:
    (out/'errors.txt').write_text(str(e));raise
finally:
    shutil.rmtree(w);z['cleanup']=not w.exists();(out/'configurations.json').write_text(json.dumps(z,indent=2)+'\n')

