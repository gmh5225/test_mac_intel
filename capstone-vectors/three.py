"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'records')
    objects={};images={};previous=m['base_commit'];reports={}
    for stage in stages:
        if stage!='base':
            descriptor=json.loads((r/(stage+'.json')).read_bytes())
            patch=r/(stage+'.patch')
            assert sha(patch)==descriptor.get('increment_sha256',descriptor['sha256']) and descriptor.get('patch_base',descriptor['parent'])==previous
            get('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree')==descriptor['tree']
            previous=descriptor['commit'];sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
            sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('score-'+stage)],check=True)
        else:shutil.copyfile(w/'runner',w/'score-base')
    from costs import collect
    collect(r,w,save,cases)
