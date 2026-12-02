from pathlib import Path
import hashlib,os,platform,shutil,subprocess as sp
def build(w,save):
    repo=w/'llvm-main';b=w/'llvm-tools-build';u='https://github.com/NeverSight/llvm-project.git'
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    run('git','clone','--depth','1','--filter=blob:none','--no-checkout','--branch','main',u,repo)
    rev=get('git','-C',repo,'rev-parse','origin/main')
    run('git','-C',repo,'sparse-checkout','init','--no-cone')
    run('git','-C',repo,'sparse-checkout','set','--no-cone','/llvm/','!/llvm/test/','!/llvm/unittests/','/bolt/','/cmake/','/third-party/')
    run('git','-C',repo,'checkout','--detach','-q',rev)
    assert get('git','-C',repo,'rev-parse','HEAD')==rev and get('git','-C',repo,'remote','get-url','origin')==u
    target={'x86_64':'X86','aarch64':'AArch64'}[platform.machine()]
    save('llvm-source',dict(repository=u,branch='main',main_at_checkout=rev,head=rev,backend=target,prebuilt=False))
    run('cmake','-G','Ninja','-S',repo/'llvm','-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DLLVM_ENABLE_PROJECTS=bolt','-DLLVM_ENABLE_RTTI=ON','-DLLVM_TARGETS_TO_BUILD='+target,'-DBOLT_ENABLE_RUNTIME=ON','-DLLVM_INCLUDE_TESTS=OFF','-DLLVM_INCLUDE_BENCHMARKS=OFF','-DLLVM_INCLUDE_EXAMPLES=OFF','-DLLVM_INCLUDE_DOCS=OFF','-DLLVM_ENABLE_LIBXML2=OFF','-DLLVM_PARALLEL_LINK_JOBS=1')
    run('cmake','--build',b,'--target','llvm-bolt','merge-fdata','bolt_rt','--parallel','4')
    tools=w/'layout-tools';tools.mkdir();hashes={}
    for src in (b/'bin/llvm-bolt',b/'bin/merge-fdata',b/'lib/libbolt_rt_instr.a'):
        dest=tools/src.name;shutil.copy2(src,dest);hashes[src.name]=hashlib.sha256(dest.read_bytes()).hexdigest()
    size=sum(f.stat().st_size for root in (repo,b) for f in root.rglob('*') if f.is_file() and not f.is_symlink())
    shutil.rmtree(repo);shutil.rmtree(b);save('llvm-build',dict(main=rev,removed_bytes=size,removed=not repo.exists() and not b.exists(),tool_hashes=hashes,version=get(tools/'llvm-bolt','--version')))

