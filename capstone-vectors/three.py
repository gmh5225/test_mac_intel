from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    spec=rd(r/'source.json')
    meta=prepare(w,rd(r/'pe-inputs.json'));save('inputs',meta)
    bins={'intel':ice_lib}
    adapter=w/'held-out-gas';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1
    (adapter/'Cargo.toml').write_text(cargo.replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text();assert rust.count('IntelFormatter')==3
    (adapter/'iced.rs').write_text(rust.replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text());shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--locked','--release','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke
    run('cargo','build','--locked','--release',cwd=adapter);bins['att']=adapter/'target/release/libiced_compare.a'
    compare={'intel':r/'intel-equivalence.cpp','att':r/'address-compare.cpp'}
    from call_cost import measured_source
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=measured_source(r,w,'intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    from collections import Counter
    import collections
    data=w/'libjpeg-pe32.text';binary=data.read_bytes();domains={};census={};programs={};archives={}
    for stage,node in spec.items():
        patch=(r/(stage+'.patch')).read_bytes();assert hashlib.sha256(patch).hexdigest()==node['sha256']
        run('git','-C',base,'apply','--index','-',input=patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        if stage=='entry':continue
        run('cmake','--build',build,'--target','capstone_static','--parallel','4');archives[stage]=sha(lib)
        for dialect in (['intel','att'] if stage=='base' else ['intel'] if stage in ('cursor','records') else ['att']):
            target=w/('normal-'+dialect+'-'+stage);run('clang++',w/(dialect+'.o'),lib,bins[dialect],*flags,'-o',target);programs[dialect+'/'+stage]=target
        c=base/'cs.c';original=c.read_text();mark="/* Keep the full decoder's stack frame"
        assert original.count(mark)==original.count('MCInst_InitX86(&mci);')==1
        c.write_text(original.replace(mark,'static uint64_t generic_count;\nuint64_t cs_profile_generic_count(void) { return generic_count; }\n\n'+mark).replace('MCInst_InitX86(&mci);','++generic_count;\n\t\tMCInst_InitX86(&mci);'))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        exe=w/'probe';run('clang++','-std=c++17','-O2','-I',base/'include',r/'probe.cpp',lib,'-lm','-o',exe)
        for dialect in (['intel','att'] if stage=='base' else ['intel'] if stage in ('cursor','records') else ['att']):
            for api in ('capstone','private'):
                for name,collection in meta['sets'].items():
                    symbols=collection['symbols'];key='/'.join((name,dialect,api,stage))
                    for detail in (0,1):
                        raw=get(exe,data,w/(name+'.tsv'),dialect,api,str(detail))
                        bysym=[[0,0] for _ in symbols];mnem=Counter();shape=Counter();flat=[]
                        for line in raw.splitlines():
                            idx,off,n,ident,full,mn=line.split('\t');idx,off,n,ident,full=map(int,(idx,off,n,ident,full))
                            begin,size,ip,sym=symbols[idx];assert begin<=off and off+n<=begin+size and full in (0,1)
                            bysym[idx][0]+=1;bysym[idx][1]+=full;flat.append((idx,off,n,ident,mn))
                            if full:
                                mnem[mn]+=1;prefix=binary[off];shape[(hex(prefix),mn)]+=1
                        assert len(flat)==(11123 if name.endswith('sse2') else 8113)
                        origin=name+'/'+dialect
                        if origin in domains:
                            assert domains[origin]==flat,(key,detail,next(((a,b) for a,b in zip(domains[origin],flat) if a!=b),None))
                        else:domains[origin]=flat
                        summary=dict(total=len(flat),full=sum(mnem.values()),mnemonics=dict(mnem.most_common()),shapes=[[*t,n] for t,n in shape.most_common()],functions={v[-1]:counts for v,counts in zip(symbols,bysym)})
                        census[key+'/'+str(detail)]=summary
        run('git','-C',base,'restore','--worktree','cs.c')
    save('census',census)
    from call_cost import cost
    profiles={}
    for name,group in meta['sets'].items():
        for dialect,stage in [('intel','records'),('att','att')]:
            key=name+'/'+dialect
            source=census['/'.join((name,dialect,'capstone',stage,'1'))]
            choices=sorted(group['symbols'],key=lambda v:(-source['functions'][v[-1]][1],v[0]))
            off,n,ip,sym=choices[0];path=w/'function.tsv';path.write_text(f'{off} {n} {ip}\n')
            ref='cursor' if dialect=='intel' else 'att_entry'
            engines={'base':(programs[dialect+'/base'],'capstone'),ref:(programs[dialect+'/'+ref],'capstone'),stage:(programs[dialect+'/'+stage],'capstone'),'iced':(frozen[dialect],'iced')}
            if dialect=='intel':engines['fast']=(frozen[dialect],'fast')
            z={}
            for tag,(exe,engine) in engines.items():
                for detail in (1,2):
                    row=cost(w,[exe,engine,str(detail),'2',data,path,'32'])
                    assert row['domain'][0]==source['functions'][sym][0]*2 and row['domain'][1]==0,(sym,tag,row['domain'],n)
                    row['top']=row.pop('functions')[:14];z[tag+'/'+str(detail)]=row
            profiles[key]=dict(symbol=sym,bytes=n,symbol_records=source['functions'][sym],engines=z)
            save('profiles',profiles)
    assert all(identity(frozen[k])==v for k,v in ids.items())
    save('complete',dict(complete=True,source=spec,isa=platform.machine(),iced=m['iced_revision'],frozen=ids,archives=archives,streams=len(census),profiled=len(profiles),inputs=meta))

