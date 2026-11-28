from pathlib import Path
import hashlib,json,platform,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;d=lambda n:next(r.parent.glob(f'round{n}-*'));repo=d(579)/'source';rd=lambda f:json.loads(f.read_bytes())
def run(*args):
    result=sp.run([str(a)for a in args],capture_output=True,text=True)
    if result.returncode:print('Failed:',args,'\n',result.stdout[-2000:],result.stderr[-2000:],flush=True);result.check_returncode()
    return result.stdout
s={t:rd(r/(t+'.json'))for t in ('tree','lane','word')}
tmp=Path(tempfile.mkdtemp(dir=r));src=tmp/'source';b=tmp/'build';stats={};tests={};images={}
try:
    run('git','clone','--shared','--no-checkout','--quiet',repo,src)
    assert Path(run('git','-C',src,'rev-parse','--show-toplevel').strip()).resolve()==src.resolve()
    run('git','-C',src,'checkout','--quiet','--detach',s['tree']['commit'])
    run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
    (tmp/'export.c').write_bytes(sp.check_output(['git','-C',d(349)/'repo','show',(d(4783)/'native-revision.txt').read_text().strip()+':capstone-vectors/export.c']))
    run('clang++','-O2','-std=c++17','-I',src/'include',r/'domain.cpp','-o',tmp/'domain')
    run('clang++','-O2','-std=c++17',r/'every-id.cpp','-o',tmp/'every-id')
    probes={}
    targets={}
    units=['x86_encoding_accuracy','x86_gfni_broadcast_detail','x86_vex_legacy_prefix','x86_evex_normalization_boundary','x86_buffer_bounds','x86_reg_access','x86_simple_output','text_option']
    for t in s:
        run('git','-C',src,'checkout','--quiet','--detach',s[t]['commit'])
        assert run('git','-C',src,'write-tree').strip()==s[t]['tree']
        run('cmake','--build',b,'--target','capstone_static',*units,'--parallel','4')
        tests[t]=run('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$')
        lib,=b.rglob('libcapstone.a');image=tmp/(t+'.dylib')
        run('clang','-fPIC','-dynamiclib','-I',src/'include','-I',src,r/'probe.c',tmp/'export.c','-Wl,-force_load,'+str(lib),'-o',image)
        images[t]=hashlib.sha256(lib.read_bytes()).hexdigest()
        if t!='tree':
            probes[t]=list(map(int,run(tmp/'every-id',tmp/'tree.dylib',image).split()))
            assert probes[t]==[65540*32,256]
            targets[t]=list(map(int,run(tmp/'domain',tmp/'tree.dylib',image).split()))
            print(t,targets[t],flush=True);assert targets[t][0]>1000000 and all(x>0 for x in targets[t]),targets[t]
    assert targets['lane']==targets['word'] and images['tree']!=images['word']
    (r/'local-verification.json').write_text(json.dumps(dict(complete=True,host=platform.machine(),forced_feature=False,source=s,tests=tests,guards=targets,archives=images,lookup_domain=probes),indent=2)+'\n')
finally:
    n=sum(f.stat().st_size for f in tmp.rglob('*') if f.is_file()and not f.is_symlink())
    shutil.rmtree(tmp);(r/'local-cleanup.json').write_text(json.dumps(dict(removed=not tmp.exists(),bytes=n))+'\n')
