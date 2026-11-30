"""Compare ordinary native process buffers with independent per-element copies."""
from pathlib import Path
from tempfile import TemporaryDirectory
from collections import Counter
import hashlib,json,subprocess as sp,platform
here=Path(__file__).resolve().parent;out=Path('observations').resolve();out.mkdir(exist_ok=True)
def run(*a):return sp.check_output(list(map(str,a)))
def sha(b):return hashlib.sha256(b).hexdigest()
def expected(w,delta,backwards,group):
    buf=bytearray((i*37+11)%256 for i in range(256));s=128;d=128+delta;step=-w if backwards else w
    for block in range(0,8,group):
        reads=[buf[s+step*i:s+step*i+w] for i in range(group)]
        for i,value in enumerate(reads):buf[d+step*i:d+step*i+w]=value
        s+=group*step;d+=group*step
    return bytes(buf)
source=here/'copy.c';data=dict(source=sha(source.read_bytes()),libc=platform.libc_ver(),kernel=platform.release(),cpu=json.loads(run('lscpu','-J'))['lscpu'],programs={})
with TemporaryDirectory(prefix='neverd-rep-') as tmp:
    for bits in (64,32):
        exe=Path(tmp)/('copy'+str(bits))
        run('gcc','-std=gnu11','-O2','-Wall','-Wextra','-Werror','-m'+str(bits),source,'-o',exe)
        first=run(exe);assert run(exe)==first
        results=[];deviations=[]
        for line in first.decode().splitlines():
            w,d,b,one,raw=line.split();w,d,b,one=map(int,(w,d,b,one));observed=bytes.fromhex(raw)
            matches=[group for group in (1,2,4,8) if expected(w,d,b,group)==observed]
            row=dict(width=w,distance=d,backward=bool(b),rep_count=1 if one else 8,sha=sha(observed),matches=matches)
            results.append(row)
            if 1 not in matches:deviations.append(row)
            if one:assert 1 in matches,row
        assert len(results)==60 and len({(r['width'],r['distance'],r['backward'],r['rep_count']) for r in results})==60
        (out/('raw-'+str(bits)+'.txt')).write_bytes(first)
        data['programs'][bits]=dict(executable=sha(exe.read_bytes()),kind=run('file','-b',exe).decode().strip(),raw=sha(first),cases=60,non_elementwise=deviations,rows=results)
        print(bits,len(deviations),[(r['width'],r['distance'],r['backward'],r['matches']) for r in deviations])
(out/'process.json').write_text(json.dumps(data,indent=2)+'\n')
