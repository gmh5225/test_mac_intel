"""Unmodified public driver, no interposition on this test path beyond the release link flags. No binary padding."""
import io,json,math,os,random,shutil,subprocess as sp
from hashlib import sha256
from elftools.elf.elffile import ELFFile
from deb_read import deb_binary

def sha(f): return sha256(f.read_bytes()).hexdigest()
def link(r,w,base,lib,flags,tag,save):
    exe=w/('foreign-'+tag)
    sp.run(['clang++','-O3','-std=c++17','-I',base/'include',r/'public-only.cpp','-Wl,-Map='+str(exe.with_suffix('.map')),lib,*flags,'-o',exe],check=True)
    save('foreign-'+tag,dict(sha=sha(exe),size=exe.stat().st_size,archive=sha(lib)))
def measure(r,w,save,get):
    policy=json.loads((r/'foreign.json').read_bytes())
    corpus={}
    for q in policy['packages']:
        arch=q['arch']
        assert arch in ('arm64','ppc64el') and q['url'].startswith('https://deb.debian.org/debian/pool/main/c/coreutils/')
        deb=w/(arch+'-axis.deb')
        sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb],check=True)
        assert sha(deb)==q['package_sha256']
        for cmd in ('ls','cat','cp'):
            key=arch+'-'+cmd
            body=deb_binary(deb,cmd)
            text=ELFFile(io.BytesIO(body)).get_section_by_name('.text')
            path=w/(key+'-sample');path.write_bytes(text.data())
            rec=dict(text=sha(path),binary=sha256(body).hexdigest(),address=text['sh_addr'],bytes=path.stat().st_size)
            assert policy['files'][key]==rec
            corpus[key]=('aarch64' if arch=='arm64' else arch,path,str(rec['address']))
        deb.unlink()
    assert len(corpus)==6
    seed='cross:'+os.environ['GITHUB_RUN_ID']+':'+os.environ['RUNNER_NAME']
    rng=random.Random(seed)
    images=[w/('foreign-'+k)for k in ('base','entry')]
    hashes=[sha(f)for f in images]
    assert len(set(hashes))==2
    slots=[w/('foreign-fixed-'+str(i))for i in range(4)]
    active=w/'public-foreign'
    for j,p in enumerate(slots):shutil.copyfile(images[j%2],p);p.chmod(0o755)
    inodes=[p.stat().st_ino for p in slots]
    assert len(set(inodes))==4
    n=policy['blocks']
    out=dict(policy=policy,affinity=sorted(os.sched_getaffinity(0)),hashes=hashes,inodes=inodes,
             exact=hashes==policy['images'],cases={},seed=seed,epochs=[])
    assert len(out['affinity'])==1
    versions=[0,1,0,1]
    def assign(ids):
        active.unlink(missing_ok=True)
        for j,p in enumerate(slots):
            if versions[j]!=ids[j]:
                shutil.copyfile(images[ids[j]],p)
                versions[j]=ids[j]
            assert p.stat().st_ino==inodes[j]
        values=[sha(p)for p in slots]
        assert [hashes[k]for k in ids]==values
        return values
    def play(key,j,count):
        arch,path,address=corpus[key]
        active.unlink(missing_ok=True)
        os.link(slots[j],active)
        vals=list(map(int,get('setarch','x86_64','-R',active,arch,path,'2',str(count),address).split()))
        assert len(vals)==6 and min(vals[:3])>0
        return vals
    for key in corpus:
        one=[play(key,j,1)for j in range(4)]
        assert all(a[2:]==policy['ref'][key] for a in one)
        reps=max(1,math.ceil(policy['min_ms']*1e6/min(z[0]for z in one)))
        truth=play(key,0,reps)[2:]
        assert truth[:2]==[z*reps for z in one[0][2:4]]
        out['cases'][key]=dict(reps=reps,one=one[0][2:],truth=truth,blocks=[])
    for b in range(n):
        first=[0,1,0,1];rng.shuffle(first)
        epoch=[]
        for ids in [first,[1-v for v in first]]:
            order=list(corpus);rng.shuffle(order)
            reads=assign(ids);epoch.append(dict(ids=ids,sha=reads,order=order))
            for key in order:
                item=out['cases'][key]
                slots_order=list(range(4));rng.shuffle(slots_order)
                pairs=[]
                for j in slots_order+slots_order[::-1]:
                    v=play(key,j,item['reps'])
                    assert v[2:]==item['truth']
                    pairs.append(v[:2])
                if len(item['blocks'])==b:item['blocks'].append([])
                item['blocks'][b].append([slots_order,pairs])
        out['epochs'].append(epoch)
        if b%15==0:save('foreign',out)
    assert out['affinity']==sorted(os.sched_getaffinity(0))
    save('foreign',out)
    active.unlink()
    for f in images+slots:f.unlink()
