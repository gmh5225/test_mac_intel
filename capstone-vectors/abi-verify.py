from pathlib import Path
import hashlib,json,os,platform,resource,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);spec=json.loads((r/'source.json').read_bytes());w=Path(tempfile.mkdtemp());cc=os.environ.get('CC','clang');isa=platform.machine()
def run(*a):return sp.check_output(a,text=True,stderr=sp.STDOUT).strip()
def save(k,v):(ev/(k+'.json')).write_text(json.dumps(v,indent=2)+chr(10))
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
def configure(k,arches,extra=()):
    b=w/k;run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_C_COMPILER='+cc,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in arches],*extra);return b
def members(lib):
    ar=shutil.which('llvm-ar') or shutil.which('ar');k=run(ar,'t',lib).splitlines();assert len(k)>40 and len(k)==len(set(k)),k
    return {n:hashlib.sha256(sp.check_output([ar,'p',lib,n])).hexdigest() for n in k}
try:
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    assert run('git','-C',src,'rev-parse','HEAD')==spec['base']['commit'];arches=('EVM','XCORE','TMS320C64X')
    builds={'mixed':configure('mixed',('ARM','AARCH64','MIPS','PPC','X86','RISCV')),'full':configure('full',('X86',*arches)),'diet':configure('diet',('X86',*arches),['-DCAPSTONE_BUILD_DIET=ON'])};out={}
    for tag in ('base','records'):
        if tag=='records':
            patch=r/'records.patch';assert sha(patch)==spec[tag]['sha256'];run('git','-C',src,'apply','--index',patch)
        assert run('git','-C',src,'write-tree')==spec[tag]['tree']
        for name,b in builds.items():
            targets=['capstone_static'] if name=='mixed' or tag=='base' else ['capstone_static','detail_option','text_option','xcore_scan']+(['cstest'] if name=='full' else [])
            run('cmake','--build',b,'--parallel','4','--target',*targets);lib,=b.rglob('libcapstone.a')
            if name=='mixed':
                data=members(lib);save('members-'+tag,data);out[tag+'/'+name]={'archive':sha(lib),'members':len(data)};continue
            binary=w/'cache-check';run(cc,'-std=c11','-O2','-I',src/'include',r/'cache.c',lib,'-lm','-o',binary);checks={}
            for arch in arches:
                if tag=='base':
                    q=sp.run([binary,arch,'example'],capture_output=True,text=True);checks[arch]=dict(returncode=q.returncode,output=(q.stdout+q.stderr)[-500:])
                else:
                    result=run(binary,arch,'domain');counts=list(map(int,result.split()));assert counts[0]==131073 and counts[1]>1000,(arch,counts);checks[arch]=counts
            if tag=='records':
                log=run('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_(detail_option|text_option|xcore_scan)$');assert '100% tests passed' in log;checks['units']=log.splitlines()[-6:]
                if name=='full':
                    exe,=[v for v in b.rglob('cstest') if v.is_file() and os.access(v,os.X_OK)]
                    for arch in arches:
                        msg=run(exe,src/'tests/details'/(arch.lower()+'.yaml'));assert 'All test cases:' in msg;checks['yaml_'+arch]=[l for l in msg.splitlines() if 'All test cases:' in l]
            out[tag+'/'+name]=checks;save('checks',out)
    a,b=[json.loads((ev/('members-'+t+'.json')).read_bytes()) for t in ('base','records')];assert a.keys()==b.keys()
    diff=[k for k in a if a[k]!=b[k]]
    save('complete',dict(complete=True,source=spec,cc=cc,compiler=run(cc,'--version').splitlines()[0],isa=isa,changed_mixed_members=diff,checks=out))
except sp.CalledProcessError as ex:
    print(str(ex),(ex.output or '')[-2100:],flush=True);raise
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))
