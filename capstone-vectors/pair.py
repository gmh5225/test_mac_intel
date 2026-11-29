from pathlib import Path
import hashlib,math,os,random,subprocess as sp
def compare_releases(w,cases,save):
    paths={s:(w/('prior-runner' if s=='prior' else 'runner')).read_bytes() for s in ('prior','now')}
    length=max(map(len,paths.values()));files={s:v.ljust(length,b'\0')for s,v in paths.items()};diff=[i for i in range(0,length,4096)if files['prior'][i:i+4096]!=files['now'][i:i+4096]]
    dst=w/'paired-runner';dst.write_bytes(files['now']);dst.chmod(0o755);inode=dst.stat().st_ino;seen=set();out={}
    def run(stage,route,mode,n,blob,ranges,bits):
        with dst.open('r+b',buffering=0)as f:
            for i in diff:
                f.seek(i);chunk=files[stage][i:i+4096];assert f.write(chunk)==len(chunk)
        assert dst.stat().st_ino==inode
        if stage not in seen:assert dst.read_bytes()==files[stage];seen.add(stage)
        return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',dst,route,str(mode),str(n),blob,ranges,str(bits)],text=True,env=dict(os.environ,CAPSTONE_MEASURE_ACCESS='1' if stage=='now' else '0')).split()))
    for case,(mode,blob,ext,bits)in cases.items():
        for api in ('capstone','private'):
            key=api+'/'+case;engine='fast'if mode else'iced'
            tags=['prior','now','prior-copy','now-copy',engine]
            def visit(tag,n):return run('now'if tag==engine else tag.partition('-')[0],engine if tag==engine else api,mode,n,blob,ext,bits)
            once={t:visit(t,1)for t in tags};assert len({tuple(s[2:5])for s in once.values()})==1
            n=max(1,math.ceil(12e6/min(s[0]for s in once.values())));expect={t:visit(t,n)[2:]for t in tags};assert all(expect[t]==expect['prior']for t in tags if t!=engine)
            rng=random.Random('released-i386/'+key);blocks=[]
            for _ in range(17):
                rng.shuffle(tags);record={}
                for tag in tags+tags[::-1]:
                    got=visit(tag,n);assert got[2:]==expect[tag]
                    pair=record.setdefault(tag,[0,0]);pair[0]+=got[0];pair[1]+=got[1]
                blocks.append(record)
            out[key]=dict(reps=n,checks=expect,cycles=blocks);save('within-release-pairs',out)
    assert len(out)==36 and seen=={'now','prior'};save('paired-images',dict(inode=inode,different_pages=len(diff),original_bytes={k:len(v)for k,v in paths.items()},digests={k:hashlib.sha256(v).hexdigest()for k,v in paths.items()}))

