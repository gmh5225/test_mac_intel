from pathlib import Path
import hashlib,json,platform,shutil,subprocess as sp

def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    get=lambda *a:sp.check_output(a,text=True).strip()
    sources=json.loads((r/'trace-source.json').read_bytes())
    expected=json.loads((r/'trace-counts.json').read_bytes())[platform.machine()]
    observations={}; controls={}; images={};arch=platform.machine()
    for stage,version in sources.items():
        if stage!='base':
            get('git','-C',src,'read-tree','--reset','-u',sources['base']['tree'])
            patch=r/(stage+'-trace.patch')
            assert hashlib.sha256(patch.read_bytes()).hexdigest()==version['sha256']
            get('git','-C',src,'apply','--index',patch)
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        assert get('git','-C',src,'write-tree')==version['tree']
        get('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-I',src,'-I',src/'include','-c',r/'wrap.c','-o',w/'wrap.o')
        get('clang++','-std=c++17','-O2','-I',src/'include','-c',r/'forms.cpp','-o',w/'forms.o')
        normal=w/'normal';traced=w/'forms'
        get('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',normal)
        get('clang++',w/'driver.o',w/'wrap.o',w/'forms.o','-Wl,--wrap=cs_decode_full_insn',lib,ice_lib,*flags,'-o',traced)
        images[stage]=dict(archive=hashlib.sha256(lib.read_bytes()).hexdigest(),score=hashlib.sha256(normal.read_bytes()).hexdigest())
        if stage in expected:assert images[stage]==expected[stage]['images']
        stage_forms={};controls[stage]={}
        for fixture in ('openssl-ifma','libmvec-amd64','putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libssl3t64-i386','libssl3t64-amd64'):
            _,raw,idx,bits=cases[fixture+'/2']
            for role in ('private','capstone'):
                key=role+'/'+fixture+'/2'; samples=[]; checks=[]
                for reps in (1,2):
                    args=[role,'2',str(reps),raw,idx,bits]
                    base=get(w/'runner',*args).split()[2:]
                    assert get(normal,*args).split()[2:]==base
                    p=sp.run([traced,*args],text=True,capture_output=True,check=True)
                    assert p.stdout.split()[2:]==base
                    checks.append(base); sample={}
                    for line in p.stderr.splitlines():
                        label,count,form,encoding,mnemonic,operands=line.split('\t',5)
                        assert label=='FORM' and form not in sample and int(count)>0 and encoding
                        sample[form]=dict(count=int(count),bytes=encoding,mnemonic=mnemonic,operands=operands)
                    samples.append(sample)
                a,b=samples; assert set(a)<=set(b)
                stable={}
                for form,v in b.items():
                    count=v['count']-a.get(form,{}).get('count',0)
                    assert count>=0,(stage,key,form)
                    if count:stable[form]=dict(v,count=count)
                total=sum(row['count'] for row in stable.values())
                if stage in expected and key in expected[stage]['visits']:assert total==expected[stage]['visits'][key],(stage,key,total)
                stage_forms[key]=dict(total=total,forms=stable,checks=checks)
                controls[stage][key]=checks
            pub=stage_forms['capstone/'+fixture+'/2']['forms']
            private=stage_forms['private/'+fixture+'/2']['forms']
            assert all(k in pub and v['count']<=pub[k]['count'] for k,v in private.items()),(stage,fixture)
        if stage!='base':assert controls[stage]==controls['base']
        observations[stage]=stage_forms;save('forms-'+stage,stage_forms)
    save('complete',dict(complete=True,isa=arch,source=sources,images=images,oracles=controls,rows=len(observations['base'])))

