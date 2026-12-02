from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;p=r.parent;src=p/'source';iced=p/'iced-source';out=p/'evidence';out.mkdir()
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a,**k):sp.run(a,check=True,**k)
def save(n,data):(out/(n+'.json')).write_text(json.dumps(data,indent=2)+'\n')
q=json.loads((r/'source.json').read_bytes());abi=os.environ['ABI'];cc=os.environ['CC']
rust={'x86_64':'x86_64-unknown-linux-gnu','i686':'i686-unknown-linux-gnu','ppc32':'powerpc-unknown-linux-gnu','ppc64':'powerpc64-unknown-linux-gnu'}[abi]
cpu={'x86_64':'x86_64','i686':'i686','ppc32':'powerpc','ppc64':'powerpc64'}[abi]
cross=abi!='x86_64';triple=get(cc,'-dumpmachine');emulator={'x86_64':[],'i686':['qemu-i386'],'ppc32':['qemu-ppc'],'ppc64':['qemu-ppc64']}[abi]
w=Path(tempfile.mkdtemp());results={};source=get('git','-C',src,'rev-parse','HEAD');ice=get('git','-C',iced,'rev-parse','HEAD');assert source==q['base']['commit'] and ice=='8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31'
try:
    args=['cmake','-G','Ninja','-S',src,'-B',w/'build','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER='+cc,'-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    if cross:args+=['-DCMAKE_SYSTEM_NAME=Linux','-DCMAKE_SYSTEM_PROCESSOR='+cpu]
    for stage in ('base','grouped'):
        if stage=='grouped':
            patch=r/'grouped.patch';assert hashlib.sha256(patch.read_bytes()).hexdigest()==q[stage]['sha256']
            run('git','-C',src,'apply','--index',patch);assert get('git','-C',src,'write-tree')==q[stage]['tree']
        run(*args);run('cmake','--build',w/'build','--target','capstone_static','--parallel','4')
        lib,=(w/'build').rglob('libcapstone.a');exe=w/'probe'
        run(cc,'-std=c99','-O2','-static','-I',src/'include',r/'narrow.c',lib,'-o',exe)
        row=sp.run([*emulator,exe],capture_output=True,text=True)
        results[stage]=dict(returncode=row.returncode,mismatches=row.stderr.splitlines(),elf=get('file',exe),archive=hashlib.sha256(lib.read_bytes()).hexdigest())
        run(cc,'-std=c99','-O2','-static','-I',src/'include',r/'custom.c',lib,'-o',w/'custom')
        custom=sp.run([*emulator,w/'custom'],capture_output=True,text=True)
        results[stage]['custom']=dict(returncode=custom.returncode,diagnostic=custom.stderr.strip())
        if stage=='grouped':
            assert row.returncode==0,row.stderr[:3000]
            assert custom.returncode==0,custom.stderr[:3000]
            run(cc,'-std=c99','-O2','-static','-I',src/'include',r/'exhaustive.c',lib,'-o',w/'exhaustive')
            trials=int(get(*emulator,w/'exhaustive'))
            assert trials==397056
            results[stage]['exhaustive_records']=trials
        save('observed',results)
    ad=w/'iced';(ad/'src').mkdir(parents=True);shutil.copyfile(r/'iced.rs',ad/'src/main.rs')
    (ad/'Cargo.toml').write_text('[package]\nname="iced_abi"\nversion="0.1.0"\nedition="2021"\n[dependencies.iced-x86]\npath="'+str(iced/'src/rust/iced-x86')+'"\ndefault-features=false\nfeatures=["std","decoder","gas"]\n')
    run('rustup','target','add',rust)
    opt=dict(os.environ);opt['CARGO_TARGET_'+rust.upper().replace('-','_')+'_LINKER']=cc
    run('cargo','build','--release','--target',rust,cwd=ad,env=opt)
    libroot=Path('/usr')/triple
    count=int(get(*emulator,*(['-L',libroot] if cross else []),ad/'target'/rust/'release/iced_abi'));assert count==180
    save('complete',dict(complete=True,cc=get(cc,'--version').splitlines()[0],target=triple,abi=abi,iced=ice,iced_cases=count,source=q,cases=count,results=results))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
