import hashlib,json,os,platform,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*a):return sp.check_output(a,text=True).strip()
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a):sp.run(a,check=True)
    rd=lambda f:json.loads(f.read_bytes());stages=rd(r/'source.json');isa=platform.machine();ref=rd(r/'base-images.json')[isa];objects={};images={}
    for stage,q in stages.items():
        if stage!='base':
            get('git','-C',base,'read-tree','--reset','-u',stages['base']['tree']);patch=r/(stage+'.patch')
            assert sha(patch)==q['sha256'] and q['parent']==stages['base']['commit']
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==q['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        names=get('ar','t',lib).splitlines();objects[stage]={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in names}
        if stage=='base':assert sha(lib)==ref['archive'] and objects[stage]==ref['objects']
        else:
            changes={k for k in objects['base'] if objects['base'][k]!=objects[stage][k]}
            assert changes=={dict(mips='MipsMapping.c.o',ppc='PPCMapping.c.o')[stage]},changes
        exe=w/('foreign-'+stage);run('clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',lib,*flags,'-o',exe)
        shutil.copyfile(exe,w/('foreign-'+stage+'-copy'));images[stage]=dict(lib=sha(lib),exe=sha(exe),tree=q['tree'])
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    from foreign_program import compare
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});compare(r,w,save)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'records.cpp','-ldl','-o',w/'records')
    out={}
    for tag in ('mips','ppc'):
        real=w/(tag+'64el-ls.text');v=list(map(int,get(w/'records',w/'base.so',w/(tag+'.so'),real,tag).split()));assert v[0]>600000 and min(v[1:])>0
        out[tag]=v
    save('complete',dict(complete=True,isa=isa,stages=images,source=stages,records=out))

