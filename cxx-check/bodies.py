"""Recompile and execute the complete extracted function bodies on Win32."""
import concurrent.futures
import hashlib
import subprocess
from pathlib import Path
sources = sorted(Path('cxx-check/generated').glob('*.cpp'))
assert len(sources)==8
def check(task):
    src, compiler, opt = task
    key=src.stem+'-'+compiler+'-'+opt
    flags=['/nologo','/w','/EHsc','/MD','/std:c++17','/'+opt]
    if compiler=='clang-cl':
        flags+=['/clang:-m32','/clang:-fno-strict-aliasing']
    subprocess.run([compiler,*flags,'/Fo'+key+'.obj','/Fe'+key+'.exe',str(src)],check=True,timeout=80)
    f=Path(key+'.exe').resolve()
    data=f.read_bytes()
    offset=int.from_bytes(data[60:64],"little")
    assert data[offset:offset+6]==b"PE\x00\x00L\x01"
    result=subprocess.run([str(f)],timeout=30)
    assert result.returncode==0,(key,result.returncode)
    print("WIN32_BODY",src.stem,compiler,opt,hashlib.sha256(src.read_bytes().replace(b'\r\n',b'\n')).hexdigest(),hashlib.sha256(data).hexdigest(),flush=True)
    return 42
with concurrent.futures.ThreadPoolExecutor(3) as pool:
    checks=list(pool.map(check, [(p,c,o) for p in sources for c in ('cl','clang-cl') for o in ('Od','O2')]))
assert sum(checks)==1344
print("PASSED_BODIES",len(checks),sum(checks))
