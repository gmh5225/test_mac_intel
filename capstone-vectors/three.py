from pathlib import Path
import hashlib,json,platform,subprocess as sp
from public_clients import link

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    digest=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    rd=lambda f:json.loads(f.read_bytes())
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    isa=platform.machine();spec=rd(r/'source.json');expected=rd(r/'qualified-images.json')[isa]
    driver=w/'att.o';run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',driver)
    ident={};fresh={};trans={};streams={}
    for tag,node in spec.items():
        f=r/(tag+'.patch');assert digest(f)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if f.stat().st_size:run('git','-C',base,'apply','--index',f)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static');link(r,w,base,lib,flags,tag,save)
        exe=w/('att-'+tag);run('clang++',driver,lib,ice_lib,*flags,'-o',exe)
        value=dict(archive=digest(lib),att=digest(exe),public=digest(w/('api-'+tag)))
        ident[tag]=value
        target={'amd_byte':'byte' if isa=='x86_64' else 'base','amd_typed':'typed' if isa=='x86_64' else 'base','native':'byte' if isa=='x86_64' else 'typed'}.get(tag,tag)
        assert value['archive']==expected[target] and value==ident[target],(isa,tag,target,value,ident[target])
        tests=w/'regression';run('clang','-std=c11','-O2','-I',base/'include',r/'detail_option.c',lib,'-lm','-o',tests);run(tests);fresh[tag]=True
        t=w/'trans';run('clang','-std=c11','-O2','-I',base/'include',r/'transitions.c',lib,'-lm','-o',t)
        trial=[list(map(int,row.split())) for row in get(t).splitlines()];assert trial==rd(r/'transition-oracle.json');trans[tag]=trial
        if tag!='base' and target!='base':
            t=w/'streams';run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DX86_ATT_REGISTER_OUTPUT','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',r/'stream.c',lib,'-lm','-o',t)
            states=int(get(t));assert states==3158016;streams[tag]=states
        save('images',ident)
    save('complete',dict(complete=True,isa=isa,source=spec,images=ident,real_source=expected,regression=fresh,transitions=trans,streams=streams))

