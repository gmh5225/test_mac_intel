from pathlib import Path
import json,os,platform,shutil,subprocess as sp,tempfile
p=Path(__file__).resolve().parent;root=p.parent/'source';o=p.parent/'evidence';o.mkdir(exist_ok=True);src=json.loads((p/'source.json').read_bytes());profile=os.environ['CHECK_PROFILE'];w=Path(tempfile.mkdtemp());j=dict(complete=False,profile=profile,system=platform.system(),machine=platform.machine(),source=src,profiles={})
def run(*a,expected=0):
    q=sp.run(a,capture_output=True,text=True)
    if q.returncode!=expected:
        (o/'errors.txt').write_text((q.stdout+q.stderr)[-8000:]);raise RuntimeError((a[0],q.returncode,(q.stdout+q.stderr)[-480:]))
    return q.stdout
try:
    assert run('git','-C',root,'rev-parse','HEAD').strip()==src['base']
    win=platform.system()=='Windows';options={
      'full':['static','reduced','diet','noatt'], 'static':['static','reduced','diet'],'shared':['shared','shared-noatt'],'sanitize':['asan-ubsan']}
    for label in options[profile]:
        flags=[]
        if 'noatt' in label:flags+=['-DCAPSTONE_X86_ATT_DISABLE=ON']
        if label=='reduced':flags+=['-DCAPSTONE_X86_REDUCE=ON']
        if label=='diet':flags+=['-DCAPSTONE_BUILD_DIET=ON']
        if label=='asan-ubsan':flags+=['-DCMAKE_C_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer','-DCMAKE_EXE_LINKER_FLAGS=-fsanitize=address,undefined']
        share='shared' in label; b=w/label
        shapes=j['profiles'][label]={}
        for stage in ['base','fixed']:
            if stage=='fixed':
                patch=sp.check_output(['git','-C',p,'show','HEAD:portable-next/aliases.patch'])
                assert __import__('hashlib').sha256(patch).hexdigest()==src['patch_sha256']
                sp.run(['git','-C',root,'apply','--cached','-'],input=patch,check=True)
                run('git','-C',root,'checkout-index','--force','--',*src['files'])
                assert not run('git','-C',root,'diff','--name-only')
                assert run('git','-C',root,'write-tree').strip()==src['tree']
            run('cmake','-G','Ninja','-S',root,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS='+('OFF' if share else 'ON'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if share else 'OFF'),'-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*flags)
            run('cmake','--build',b,'--parallel','3','--target',*(['capstone_shared'] if share else ['x86_encoding_accuracy','capstone_static']))
            if not share:
                t=run('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_x86_encoding_accuracy$')
                assert '100% tests passed' in t
            libs=[f for f in b.rglob('*') if f.name.lower() in (('capstone.lib','libcapstone.dylib','libcapstone.so') if share else ('capstone.lib','capstone_static.lib','libcapstone.a'))]
            assert libs,(label,list(b.glob('*')))
            lib=libs[0];apis=['public']+([] if share else ['private']);rec={}
            for api in apis:
                c=p/'domain.c';exe=b/('domain-'+api+('.exe' if win else ''));macro=['-DFIXED'] if api=='private' else []
                if win:
                    runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
                    args=['cl','/nologo','/O2','/std:c11',runtime,'/Fo:'+str(b/'domain.obj'),'/I'+str(root/'include'),*macro,c,lib,'/Fe:'+str(exe)]
                else:
                    cc=os.environ.get('CC','cc');args=[cc,'-std=c11','-O2','-I'+str(root/'include'),*macro,c,lib,'-o',exe]
                    if share:args+=['-Wl,-rpath,'+str(lib.parent)]
                    if label=='asan-ubsan':args+=['-fsanitize=address,undefined']
                run(*args);rec[api]=[int(w) for w in run(exe,'canonical' if stage=='base' else 'raw').split()]
                assert rec[api][0]>100000 and (rec[api][2]==0 if label=='reduced' else rec[api][2]>0),(label,rec)
            shapes[stage]=rec
            if stage=='fixed':
                assert shapes['base']==shapes['fixed'],shapes
                run('git','-C',root,'reset','--hard',src['base'])
        shutil.rmtree(b)
    j['complete']=True
finally:
    shutil.rmtree(w);j['cleanup']=not w.exists();(o/'configurations.json').write_text(json.dumps(j,indent=2)+'\n')

