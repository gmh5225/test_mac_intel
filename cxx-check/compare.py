from pathlib import Path
import subprocess as sp,hashlib,re
s=Path('cxx-check/finally.c').read_text()
exe='run.exe'
def inspect(key,source,args,expect=True):
    Path('scratch.c').write_text(source)
    cmd=['clang-cl','--target=i686-pc-windows-msvc','/EHa','/clang:-fno-strict-aliasing','/clang:-fno-delete-null-pointer-checks','/clang:-fwrapv','/nologo','/std:c11','/TC','/O2','/Fe:'+exe,*args,'scratch.c']
    p=sp.run(cmd,stdout=sp.PIPE,stderr=sp.STDOUT,text=True)
    if p.returncode:
        print('COMPILE',key,p.returncode,p.stdout[:92],flush=True)
        return False
    p=sp.run([str(Path(exe).resolve())],stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=20)
    print('TRIAL',key,hashlib.sha256(source.encode()).hexdigest()[:10],hex(p.returncode&0xffffffff),p.stdout.splitlines()[-3:],flush=True)
    return p.returncode==0 and 'I386 OK 1152 checks' in p.stdout
aligned=['/clang:-mstack-alignment=16']
x=inspect('aligned',s,aligned)
y=inspect('no-passes',s,[*aligned,'/clang:-Xclang','/clang:-disable-llvm-passes'])
z=inspect('no-inline',s,[*aligned,'/clang:-fno-inline-functions'])
inspect('no-fp-split',s,[*aligned,'/clang:-fno-omit-frame-pointer'])
inspect('volatile-frame',s.replace('_Alignas(16) struct','_Alignas(16) volatile struct'),aligned)
inspect('volatile-load',s.replace('*(uint32_t *)','*(volatile uint32_t *)'),aligned)
inspect('volatile-both',s.replace('_Alignas(16) struct','_Alignas(16) volatile struct').replace('*(uint32_t *)','*(volatile uint32_t *)'),aligned)
inspect('no-fwait',s.replace('__asm { fwait };',';'),aligned)
inspect('clang-pragma','#pragma clang optimize off\n'+s+'\n#pragma clang optimize on\n',aligned)
inspect('no-sibling',s,[*aligned,'/clang:-fno-optimize-sibling-calls'])
inspect('no-vector',s,[*aligned,'/clang:-fno-vectorize','/clang:-fno-slp-vectorize'])
inspect('o1',s,[*aligned,'/clang:-O1'])
inspect('o0',s,['/clang:-O0'])
assert x or y or z
