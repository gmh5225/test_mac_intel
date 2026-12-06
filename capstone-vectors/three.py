from pathlib import Path
import json
import platform
import shutil
import subprocess as sp

from call_cost import cost, measured_source


def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    assert platform.machine()=='x86_64'
    def run(*args,**kwargs): sp.run(args,check=True,**kwargs)
    def get(*args): return sp.check_output(args,text=True).strip()
    rd=lambda f:json.loads(f.read_bytes())
    import hashlib
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    node=rd(r/'source.json')['base']
    patch=r/'base.patch'
    assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
    if patch.stat().st_size: run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree')==node['tree']
    run('cmake','--build',build,'--parallel','4','--target','capstone_static','capstone_x86_printer_access')
    helper,=build.rglob('libcapstone_x86_printer_access.a')
    helpers=[helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
             '-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld')]
    save('cpu',json.loads(get('lscpu','--json')))
    save('tested-source',node)
    fmt=w/'gas-profile'
    fmt.mkdir()
    ice=r.parent/'iced-source'
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ice)).replace('"intel"','"gas"')
    (fmt/'Cargo.toml').write_text(cargo)
    (fmt/'iced.rs').write_text((r/'iced.rs').read_text().replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text())
    shutil.copyfile(r/'Cargo.lock',fmt/'Cargo.lock')
    run('cargo','build','--locked','--release',cwd=fmt)
    gas=fmt/'target/release/libiced_compare.a'
    native_program=w/'capstone-profile'
    iced_program=w/'iced-profile'
    census=w/'family-census'
    run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include',measured_source(r,w,'att-driver.cpp'),
        lib,*helpers,*flags,'-o',native_program)
    run('clang++','-std=c++17','-O3','-DNDEBUG',measured_source(r,w,'gas-only.cpp'),gas,*flags,'-o',iced_program)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'family.cpp',lib,*flags,'-o',census)
    result={}
    for sample in ('libmvec-amd64','openssl-expanded','putty-complete'):
        _,blob,index,bits=cases[sample+'/0']
        assert bits=='64'
        result[sample]={'families':{k:int(v) for k,v in (row.split() for row in get(census,blob,index).splitlines())},
                        'profiles':{}}
        for mode in (0,1,2,4):
            row={}
            for engine,path in (('private',native_program),('iced',iced_program)):
                v=cost(w,[path,engine,str(mode),'1',blob,index,bits])
                v['functions']=v['functions'][:80]
                row[engine]=v
            assert row['private']['domain']==row['iced']['domain'],(sample,mode,row)
            assert sum(result[sample]['families'].values())==sum(row['private']['domain'][:2])
            result[sample]['profiles'][mode]=row
            save('profile-results',result)
    save('complete',dict(complete=True,source=node,programs=len(result)))

