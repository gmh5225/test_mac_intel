"""Compare the production and prototype ABI at executed machine instructions and check each native return."""
import hashlib,json,platform,subprocess as sp
from sites import collect as profile
def collect(r,w,src,build,lib,iced,flags,save,m,cases):
    host=platform.machine();sha=lambda file:hashlib.sha256(file.read_bytes()).hexdigest()
    meta=json.loads((r/'ordinary.json').read_bytes());q=json.loads((r/'tree.json').read_bytes())
    assert meta['parent']==q['commit']
    def run(*a):return sp.check_output(a,text=True).strip()
    assert run('git','-C',src,'write-tree')==q['tree']
    stages={}
    for stage in ('base','ordinary'):
        if stage=='ordinary':
            patch=r/'ordinary.patch';assert sha(patch)==meta['sha256']
            run('git','-C',src,'apply','--index',patch)
            assert run('git','-C',src,'write-tree')==meta['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            run('clang++',w/'driver.o',lib,iced,*flags,'-o',w/'runner')
        images=dict(archive=sha(lib),score_program=sha(w/'runner'))
        expected=json.loads((r/'base-images.json').read_bytes())[host]
        if stage=='base':assert all(expected[k]==v for k,v in images.items())
        else:assert all(expected[k]!=v for k,v in images.items())
        def write(name,record):
            save(stage+'-'+name,record)
            if name=='complete':stages[stage]=record
        profile(r,w,src,build,lib,iced,flags,write,m,cases,images)
    save('complete',dict(complete=True,host=host,stages=stages,source=meta,baseline=q))

