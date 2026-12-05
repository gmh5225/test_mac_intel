from pathlib import Path
from public_clients import link
from public_samples import check_public
import hashlib,json,platform,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    spec=rd(r/'source.json');images={};previous={};known=rd(r/'known-images.json')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag,node in spec.items():
        assert get('git','-C',base,'write-tree')==node['from_tree']
        if node['sha256']!=sha(b''):
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==node['sha256'];run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        o={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        delta=sorted(n for n in set(previous)|set(o) if o.get(n)!=previous.get(n));previous=o
        if tag=='base':release_objs=o
        if tag=='packed':anchor=o
        if tag in ('entry','records'):
            changed=sorted(name for name in o if o[name]!=anchor[name])
            assert changed==['X86ATTInstPrinter.c.o','X86ATTRegisterOutput.c.o'],changed

        save('changed-objects-'+tag,delta)
        program=w/('cache-'+tag);run('clang','-O2','-I',base/'include',r/'cache.c',lib,'-lm','-o',program)
        import resource
        resource.setrlimit(resource.RLIMIT_CORE,(0,0))
        checks={}
        if tag=='base':
            for case in ('rv64','x86-32-att'):
                test=sp.run([program,case,'example'],capture_output=True);assert test.returncode<0,(case,test.returncode,test.stderr)
                checks[case]=test.returncode
        else:
            archs=['rv'+width+order+detail for width in ('32','64') for order in ('','-noc') for detail in ('','-real','-uncomp')]
            if tag in ('entry','records'):archs += ['x86-'+width+'-'+dialect for width in ('32','64') for dialect in ('intel','att')]
            for case in archs:
                values=list(map(int,get(program,case,'domain').split()));assert values[0]==131073 and values[1]>1000,values
                checks[case]=values
        for width in ('32','64'):assert get(program,'rv'+width+'-be','domain')=='unsupported-mode'
        save('old-cache-'+tag,checks)
        save('release-map-objects-'+tag,{s:o[s]==release_objs[s] for s in ('ARMMapping.c.o','PPCMapping.c.o','X86Mapping.c.o')})
        probe=w/'i386-domain'
        run('clang','-std=gnu11','-O2','-I',base/'include',r/'domain.c',lib,'-lm','-o',probe)
        row=get(probe).split()
        assert len(row)==5 and int(row[0])>10000000 and row[3:]==['0','0'],row
        if tag=='base':vex_oracle=row
        assert row==vex_oracle,(tag,row,vex_oracle)
        save('vex-domain-'+tag,row)
        target=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,'-o',target)
        import shutil,shlex
        shutil.copy2(target,w/(target.name+'-copy'))
        link(r,w,base,lib,flags,tag,save)
        images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),objects_changed=delta)
        if tag in known and platform.machine()=='x86_64':assert all(images[tag][k]==v for k,v in known[tag].items()),(tag,images[tag],known[tag])
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        if tag!='base':
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/detail_option.c',lib,'-lm','-o',w/'cache-views')
            run(w/'cache-views')
        if tag in ('entry','records'):
            exe=w/'live-formatter'
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/x86_encoding_accuracy.c',lib,'-lm','-o',exe)
            run(exe)
        if tag=='records':
            import runpy
            src=base/'arch/RISCV';generate=runpy.run_path(str(base/'suite/synctools/alias_pattern_rows.py'))['expanded_riscv_aliases']
            assert generate(src)==(src/'RISCVGenExpandedAlias.inc').read_text()
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'callback.cpp','-ldl','-o',w/'callback')
    for a,b in [('base','packed'),('entry','records')]:
        trace=json.loads(get(w/'callback',w/(a+'.so'),w/(b+'.so')));assert trace['cases']==396 and trace['callbacks']>0
        save('abi-hooks-'+b,trace)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'address-compare.cpp','-ldl','-o',w/'address-compare')
    same={}
    for tag in ('entry','records'):
        eq=w/'address-compare';left=w/'packed.so';right=w/(tag+'.so')
        same[tag]={'guarded':list(map(int,get(eq,left,right).split()))}
        assert same[tag]['guarded'][0]>30000000
        for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64','libssl3t64-i386'):
            _,f,ix,width=cases[name+'/0'];same[tag][name]=list(map(int,get(eq,left,right,f,ix,width).split()))
            assert same[tag][name][1]>1000
    assert same['entry']==same['records']
    save('address-records',same)
    check_public(r,w,base,cases,save,platform.machine())
    from att_programs import check_att
    check_att(r,w,cases,spec,save)
    save('complete',dict(complete=True,source=spec,images=images))

