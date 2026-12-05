from public_clients import link
from pathlib import Path
import hashlib,json,platform,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda b:hashlib.sha256(b).hexdigest()
    rd=lambda f:json.loads(f.read_bytes())
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    isa=platform.machine();spec=rd(r/'source.json');ref=rd(r/'qualified-images.json')[isa];rows={};mode='variadic' if isa=='x86_64' else 'typed'
    drv=w/'att.o';run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',drv)
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch.read_bytes())==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        link(r,w,base,lib,flags,tag,save)
        test=w/('att-'+tag);run('clang++',drv,lib,ice_lib,*flags,'-o',test)
        stem=w/('api-'+tag);objects={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        out=dict(archive=sha(lib.read_bytes()),api=sha(stem.read_bytes()),att=sha(test.read_bytes()),objects=objects)
        if tag in ref:assert all(out[key]==v for key,v in ref[tag].items()),(isa,tag,{k:out[k] for k in ref[tag]},ref[tag])
        rows[tag]=out;save('identities',rows)
        if tag in ('address','combined'):
            previous=mode if tag=='address' or isa=='aarch64' else 'combined_reference'
            assert rows[tag]==rows[previous],(tag,previous,[k for k,v in out.items() if v!=rows[previous][k]])
    # The image selected on this host has exactly the code, data and
    # public driver already used by the independent timing and product runs.
    probes={}
    for tag in ['base',mode,'address','combined']:
        traces={}
        for name in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
            _,file,index,bits=cases[name+'/0']
            for detail in (1,2):
                for api in ('capstone','private'):
                    val=list(map(int,get(w/('att-'+tag),api,str(detail),'1',file,index,bits).split()));assert len(val)==6
                    traces[f'{name}/{detail}/{api}']=val[2:]
        probes[tag]=traces;assert traces==probes['base']
    cache=w/'cache';run('clang','-O2','-I',base/'include',r/'cache.c',lib,'-lm','-o',cache)
    cache_records={}
    for name,expected in rd(r/'cache-oracle.json').items():
        text=get(cache,name,'domain')
        val=text if isinstance(expected,str) else list(map(int,text.split()))
        assert val==expected,(name,val,expected)
        cache_records[name]=val
    save('old-cache',cache_records)
    # Run the release's full transition matrix in addition to the archive check.
    trans=w/'transitions';run('clang','-O2','-std=c11','-I',base/'include',r/'transitions.c',lib,'-lm','-o',trans)
    both=[list(map(int,s.split())) for s in get(trans).splitlines()];assert both==rd(r/'transition-oracle.json')
    save('records',probes);save('transitions',both)
    save('complete',dict(complete=True,isa=isa,chosen=mode,source=spec,verified=ref,archive=rows['address']['archive'],simd_archive=rows['combined']['archive'],normal_forms=len(probes['address']),transitions=both))
