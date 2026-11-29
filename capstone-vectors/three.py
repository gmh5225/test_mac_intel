"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'families', 'scoped', 'memory')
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
        exe=w/('score-'+stage);exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+stage+'-copy'))
        if stage=='base':
            sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include',r/'reference.cpp',lib,ice_lib,*flags,'-o',w/'reference'],check=True)
        names=get('ar','t',lib).splitlines();assert len(names)==len(set(names))
        if stage not in ('scoped','memory'):continue
        core=base/'cs.c';original=core.read_text();site='\t\tMCInst_InitX86(&mci);';assert original.count(site)==1
        for traced in (False,True):
            if traced:
                core.write_text(original.replace(site,'\t\textern unsigned long long observed_x86_full; ++observed_x86_full; '+site))
                sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'records.cpp',lib,*flags,'-o',w/'records'],check=True)
            observations={}
            for key,(mode,data,ranges,bits) in cases.items():
                if mode!=0:continue
                name=key.rsplit('/',1)[0]
                for detail in (0,1):
                    lines=get(w/'records',data,ranges,bits,str(detail)).splitlines();summary=list(map(int,lines[0].split()))
                    rows={}
                    for line in lines[1:]:
                        col=line.split('\t');rows[col[0]]=[int(col[1]),int(col[2]),col[3] if len(col)>3 else '']
                    assert sum(v[0]for v in rows.values())==summary[0] and (traced or not any(v[1] for v in rows.values()))
                    observations[name+'/'+str(detail)]=dict(summary=summary,rows=rows)
            reports[stage+'/'+str(int(traced))]=observations
            save('counts',reports)
        core.write_text(original)
        sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    save('complete',dict(complete=True,source=json.loads((r/'source.json').read_bytes()),stages=stages,isa=platform.machine()))
