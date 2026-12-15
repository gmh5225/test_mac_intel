"""Run complete caller and print path with normal results and controlled diagnostic inputs."""
import concurrent.futures
import hashlib
import json
from pathlib import Path
import subprocess
root=Path("cxx-check/diagnostic")
expect=json.loads((root/"expected.json").read_text())
assert len(expect)==4
def run(t):
    stem,cc,opt=t
    key=f'{stem}-{cc}-{opt}'
    flags=[cc,'/nologo','/w','/MD','/'+opt]
    if cc=='clang-cl':
        flags+=['/clang:-m32','/clang:-fno-strict-aliasing']
    obj=[]
    for lang,ext,standard in [('TC','c','c17'),('TP','cpp','c++17')]:
        src=root/(stem+'.'+ext)
        assert hashlib.sha256(src.read_bytes().replace(b'\r\n',b'\n')).hexdigest()==expect[stem]['src'][len(obj)]
        obj.append(key+'-'+ext+'.obj')
        cmd=flags+['/c','/'+lang,'/std:'+standard,'/Fo'+obj[-1],str(src)]
        if ext=='cpp':cmd+=['/EHsc']
        subprocess.run(cmd,check=True,timeout=90)
    fn=Path(key+'.exe')
    subprocess.run([*flags,*obj,'/Fe'+str(fn)],check=True,timeout=60)
    image=fn.read_bytes()
    pos=int.from_bytes(image[60:64],'little')
    assert image[pos:pos+6]==b'PE\0\0L\x01'
    res=subprocess.run([str(fn.resolve())],capture_output=True,timeout=40)
    assert res.returncode==0,(key,res.returncode,res.stdout[:300],res.stderr[:600])
    hashes=[]
    for k,data in [('stdout',res.stdout),('stderr',res.stderr)]:
        lines=data.decode('ascii').splitlines()
        expected=expect[stem][k]
        assert lines==expected,(key,k,len(lines),[(i,v,w)for i,(v,w) in enumerate(zip(lines,expected)) if v!=w][:5])
        hashes.append(hashlib.sha256('\n'.join(lines).encode()).hexdigest())
    print("UCRT_OK",stem,cc,opt,hashlib.sha256(image).hexdigest(),*hashes,flush=True)
    return len(expect[stem]['stdout'])+len(expect[stem]['stderr'])
with concurrent.futures.ThreadPoolExecutor(3)as pool:
    counts=list(pool.map(run,[(s,c,o) for s in expect for c in ['cl','clang-cl'] for o in ['Od','O2']]))
assert sum(counts)==1920
print('PASSED_UCRT',len(counts),sum(counts))
