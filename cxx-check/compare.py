from pathlib import Path
import subprocess as sp,hashlib
source=Path('cxx-check/finally.c')
results=[]
for compiler,opts in [('cl',[]),('clang-cl',['--target=i686-pc-windows-msvc','/EHa','/clang:-fno-strict-aliasing','/clang:-fasync-exceptions','/clang:-fno-delete-null-pointer-checks','/clang:-fwrapv'])]:
    for lev in ['Od','O2']:
        for mode in (['default'] if compiler=='cl' or lev=='Od' else ['default','aligned','noinline','backend']):
            args=opts+dict(default=[],aligned=['/clang:-mstack-alignment=16'],noinline=['/clang:-fno-inline-functions'],backend=['/clang:-Xclang','/clang:-disable-llvm-passes'])[mode]
            exe=Path(f'finally-{compiler}-{lev}-{mode}.exe')
            p=sp.run([compiler,'/nologo','/std:c11','/TC','/'+lev,*args,'/Fe:'+str(exe),source],stdout=sp.PIPE,stderr=sp.STDOUT,text=True)
            if p.returncode:
                print('COMPILE',exe,p.returncode,p.stdout[:250],flush=True)
                results.append((compiler,lev,mode,False))
                continue
            p=sp.run([str(exe.resolve())],stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=25)
            print('VERIFY',exe,hashlib.sha256(exe.read_bytes()).hexdigest(),hex(p.returncode&0xffffffff),p.stdout.splitlines()[-3:],flush=True)
            results.append((compiler,lev,mode,p.returncode==0 and 'I386 OK 1152 checks' in p.stdout))
print('RESULTS',results,flush=True)
assert all(any(c==compiler and l==lev and ok for c,l,m,ok in results) for compiler in ['cl','clang-cl'] for lev in ['Od','O2'])
