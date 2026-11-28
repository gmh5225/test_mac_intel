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
    run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
    (tmp/'export.c').write_bytes(sp.check_output(['git','-C',d(349)/'repo','show',(d(4783)/'native-revision.txt').read_text().strip()+':capstone-vectors/export.c']))
    run('clang++','-O2','-std=c++17','-I',src/'include',r/'domain.cpp','-o',tmp/'domain')
    targets={}
    units=['x86_encoding_accuracy','x86_gfni_broadcast_detail','x86_vex_legacy_prefix','x86_evex_normalization_boundary','x86_buffer_bounds','x86_reg_access','x86_simple_output','text_option']
    for t in s:
        run('git','-C',src,'checkout','--quiet','--detach',s[t]['commit'])
        assert run('git','-C',src,'write-tree').strip()==s[t]['tree']
        run('cmake','--build',b,'--target','capstone_static',*units,'--parallel','4')
        tests[t]=run('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$')
        lib,=b.rglob('libcapstone.a')
        if t=='word':
            run('clang++','-std=c++17','-O2','-I',src/'include',src/'suite/synctools/x86_simple_output.cpp',lib,'-o',tmp/'gen')
            for opt,filename in (([],'X86GenSimpleOutput.inc'),(['--test32-registers'],'X86GenTest32Registers.inc')):
                generated=run(tmp/'gen',*opt)
                assert generated==(src/'arch/X86'/filename).read_text(),filename
        image=tmp/(t+'.dylib')
        run('clang','-fPIC','-dynamiclib','-I',src/'include',tmp/'export.c','-Wl,-force_load,'+str(lib),'-o',image)
        images[t]=hashlib.sha256(lib.read_bytes()).hexdigest()
        import shlex
        row=next(c for c in json.loads((b/'compile_commands.json').read_bytes()) if Path(c['file']).name=='X86MemoryFallback32.c')
        args=shlex.split(row['command']);obj=tmp/'probe.o';args[args.index('-o')+1]=str(obj);args[args.index('-c')+1]=str(r/'address-probe.c')
        sp.run(args+['-I',str(src)],cwd=row['directory'],check=True)
        reg_args=list(args); reg_obj=tmp/'reg-probe.o'
        reg_args[reg_args.index('-o')+1]=str(reg_obj)
        reg_args[reg_args.index('-c')+1]=str(r/'register-probe.c')
        sp.run(reg_args+['-I',str(src)],cwd=row['directory'],check=True)
        for file,exe in (('address-oracle.cpp','address-oracle-'),('address-count.cpp','address-count-')):
            run('clang++','-O2','-std=c++17','-I',src,'-I',src/'include',r/file,obj,reg_obj,lib,'-o',tmp/(exe+t))
        stage='base' if t=='tree' else t
        targets[t]=list(map(int,run(tmp/('address-oracle-'+t),stage).split()));print(t,targets[t],flush=True)
        counts={}
        corpus=d(3208)
        for name,f in rd(corpus/'manifest.json')['inputs'].items():
            bits='32' if 'i386' in name or 'putty-32' in name else '64'
            row=list(map(int,run(tmp/('address-count-'+t),corpus/f['text'],corpus/f['extents'],bits).splitlines()[0].split()))
            counts[name]=row[7];assert row[7]==rd(r/'expected.json')[name][stage],(name,t,row)
        stats[t]=counts
    assert targets['tree'][1:]==[0,0] and 0<targets['lane'][2]<=targets['word'][2] and images['tree']!=images['word']
    (r/'local-verification.json').write_text(json.dumps(dict(complete=True,host=platform.machine(),forced_feature=False,source=s,tests=tests,generated=["X86GenSimpleOutput.inc","X86GenTest32Registers.inc"],guards=targets,real=stats,archives=images),indent=2)+'\n')
finally:
    n=sum(f.stat().st_size for f in tmp.rglob('*') if f.is_file()and not f.is_symlink())
    shutil.rmtree(tmp);(r/'local-cleanup.json').write_text(json.dumps(dict(removed=not tmp.exists(),bytes=n))+'\n')
