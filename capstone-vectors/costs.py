"""Attribute dynamic work on identical input extents to exclusive machine-code symbols."""
from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp
from counter import profile
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*args):return sp.check_output(args,text=True).strip()
    def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
    subjects=json.loads((r/'source.json').read_bytes())
    stages=('base','metadata','translated','reader','generated','record','cursor')
    assert set(stages)==subjects.keys()
    work={};spans={};images={};profiles={};expected={};basecommit=stages[0]
    exe=w/'cost-runner'
    for name in ('putty-32-0.85','jpeg-avx2-i386','openssl-ifma'):
        _,data,index,bits=cases[name+'/1']
        rows=[list(map(int,line.split())) for line in get(w/'runner','audit','0','1',data,index,bits).splitlines()]
        assert rows and all(x[3]==x[4] and x[5]==x[1] for x in rows)
        counts={'putty-32-0.85':282906,'jpeg-avx2-i386':7764,'openssl-ifma':3277}
        rejected=3 if name=='putty-32-0.85' else 0
        assert sum(x[4] for x in rows)==counts[name]+rejected,(name,rows[:3])
        spans[name]=dict(text=sha(data),index=sha(index),extents=len(rows),records=counts[name],rejected=rejected,bytes=sum(x[1]for x in rows))
        for mode in (1,2):work[name+'/'+str(mode)]=(str(mode),data,index,bits)
    save('extents',spans)
    for stage in stages:
        ref=subjects[stage]
        if stage!='base':
            desc=json.loads((r/(stage+'.json')).read_bytes());patch=r/(stage+'.patch')
            assert desc['patch_base']==subjects[basecommit]['commit'] and sha(patch)==desc['increment_sha256']
            get('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree')==ref['tree']
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        basecommit=stage
        sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe],check=True)
        images[stage]=dict(tree=ref['tree'],archive=sha(lib),executable=sha(exe))
        for case,(mode,data,index,bits) in work.items():
            for engine in (('capstone','private','iced','fast')if stage=='base'else('capstone','private')):
                tag=case+'/'+engine
                args=[exe,engine,mode,'1',data,index,bits]
                direct=list(map(int,get(*args).split()))[2:]
                spec=spans[case.split('/')[0]]
                assert direct[:2]==[spec['records'],spec['rejected']],(case,engine,direct)
                oracle=expected.setdefault(tag,direct);assert direct==oracle,(stage,tag,direct,oracle)
                dump=w/'events';log=w/'valgrind.log'
                actual=list(map(int,get('valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(dump),'--log-file='+str(log),*args).split()))[2:]
                assert actual==direct,(stage,tag,actual,direct)
                files=list(w.glob('events*'))
                epoch,=[p for p in files if 'Client Request: measure' in p.read_text(errors='replace')]
                detail=profile(epoch)
                profiles[tag]=dict(events=detail['events'],totals=detail['totals'],exclusive=detail['exclusive'],records=direct)
                for p in files:p.unlink()
        save('cost-'+stage,profiles);profiles={}
        save('images',images)
    assert all(expected[key.rsplit('/',1)[0]+'/private'][:3]==v[:3] for key,v in expected.items())
    save('complete',dict(complete=True,stages=stages,source=subjects,isa=platform.machine(),valgrind=get('valgrind','--version'),compiler=get('clang','--version'),iced=m['iced_revision'],input_extents=spans))
