from pathlib import Path
import subprocess as sp,hashlib
def run(compiler,key,options,source='finally',required=True):
    flags=['--target=i686-pc-windows-msvc','/clang:-fno-strict-aliasing','/clang:-fno-delete-null-pointer-checks','/clang:-fwrapv'] if compiler=='clang-cl' else []
    exe='nested-'+key+'.exe'
    f=Path('cxx-check/'+source+'.c')
    print('INPUT',key,hashlib.sha256(f.read_text().encode()).hexdigest(),flush=True)
    command=[compiler,*flags,'/nologo','/EHa','/std:c11','/TC',*options,'/Fe:'+exe,str(f)]
    result=sp.run(command,stdout=sp.PIPE,stderr=sp.STDOUT,text=True)
    if result.returncode:
        print('COMPILE',key,result.returncode,result.stdout[:240],flush=True)
        assert not required
        return
    p=sp.run([str(Path(exe).resolve())],stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=25)
    print('RUN',key,hashlib.sha256(Path(exe).read_bytes()).hexdigest(),hex(p.returncode&0xffffffff),p.stdout.splitlines()[-3:],flush=True)
    if required:
        assert p.returncode==0 and 'I386 OK '+('192' if source=='control' else '1152')+' checks' in p.stdout
aligned=['/O2','/clang:-mstack-alignment=16']
noinline=[*aligned,'/clang:-fno-inline-functions']
for src in ['control','finally']:
    run('clang-cl',src+'-inline',aligned,src,False)
    run('clang-cl',src+'-noinline',noinline,src)
    run('clang-cl',src+'-Od',['/Od'],src)
for level in ['Od','O2']:
    run('cl','msvc-'+level,['/'+level])
run('clang-cl','natural-Ob0',['/O2','/Ob0'],'finally',False)
run('clang-cl','natural-noinline',['/O2','/clang:-fno-inline-functions'],'finally',False)
