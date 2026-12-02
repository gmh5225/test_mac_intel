from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    get=lambda *a:sp.check_output(a,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    stages=('base','copies','mixed')
    expected=json.loads((r/'reference-images.json').read_bytes())
    assert platform.machine()=='x86_64'
    images={}
    for st in stages:
        exe=w/('score-'+st)
        if st=='base':shutil.copyfile(w/'runner',exe)
        else:
            manifest=json.loads((r/(st+'.json')).read_bytes());patch=r/(st+'.patch');assert sha(patch)==manifest['increment_sha256']
            get('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==manifest['tree']
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
            sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe],check=True)
        exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+st+'-copy'))
        images[st]=dict(archive=sha(lib),executable=sha(exe))
        assert all(v==expected[st][k] for k,v in images[st].items()),(st,images[st],expected[st])
    save('images',images)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    score=FixedProgram(w,'score',save);panels={}
    for name in ('openssl-ifma','putty-32-0.85','putty-64-0.85','libmvec-amd64','jpeg-avx2-i386'):
        for mode in (1,2):
            case=name+'/'+str(mode);_,f,ix,bits=cases[case]
            tags=['copies','copies-copy','mixed','mixed-copy']
            def once(st,reps):
                return list(map(int,get('setarch','x86_64','-R',score.select(st),'private',str(mode),str(reps),f,ix,bits).split()))
            warm={st:once(st,2)for st in tags};assert len({tuple(v[2:])for v in warm.values()})==1
            reps=max(2,math.ceil(2*45000000/min(v[0]for v in warm.values())));oracle=once('copies',reps)[2:]
            if name=='openssl-ifma':assert oracle[:2]==[3277*reps,0]
            blocks=[];rng=random.Random(case+platform.node()+os.environ['GITHUB_RUN_ID'])
            for _ in range(25):
                rng.shuffle(tags);block={st:[0,0]for st in tags}
                for st in tags+tags[::-1]:
                    x=once(st,reps);assert x[2:]==oracle,(case,st)
                    for col in (0,1):block[st][col]+=x[col]
                blocks.append(block)
            panels[case]=dict(reps=reps,oracle=oracle,warm=warm,blocks=blocks);save('timings',panels)
    save('complete',dict(complete=True,images=images,panels=len(panels),cpu=get('lscpu')))
