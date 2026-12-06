from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    save('cpu',json.loads(get('lscpu','--json')))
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
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=r/('intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/(dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    from elftools.elf.elffile import ELFFile
    assert platform.machine()=='x86_64'
    nodes=rd(r/'source.json');ref=rd(r/'expected-images.json')['x86_64']
    wrap='-Wl,--wrap=X86_get_printer_op_access,--defsym=__wrap_X86_get_printer_op_access=X86_get_op_access'
    scripts={}
    for kind,after in [('text','.fini'),('rodata','.eh_frame_hdr')]:
        section='.cs_x86_operand_access_'+kind
        script=w/(kind+'.ld')
        script.write_text('SECTIONS { '+section+' : { *('+section+') } } INSERT BEFORE '+after+';\n')
        scripts[kind]='-Wl,-T,'+str(script)
    epochs={'natural':[],'code':[scripts['text']],'data':[scripts['rodata']],'both':[scripts['text'],scripts['rodata']]}
    images={};addresses={}
    def link(label,ld):
        prog=w/('att-'+label);run('clang++',w/'att.o',lib,bins['att'],*flags,*ld,'-o',prog)
        shutil.copyfile(prog,w/(prog.name+'-copy'))
        images[label]=sha(prog)
        with prog.open('rb') as f:
            e=ELFFile(f)
            assert not any(seg['p_type']=='PT_LOAD' and seg['p_flags']&3==3 for seg in e.iter_segments())
            address={sec.name:[sec['sh_addr'],sec['sh_size'],sec['sh_flags']] for sec in e.iter_sections() if sec['sh_flags']&2}
            addresses[label]=address
    for tag,node in nodes.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==ref[tag]['ar']['archive']
        if tag=='base':
            link('base',[]);assert images['base']==ref['base']['programs']['att']
        else:
            link('compact',[]);assert images['compact']==ref['entry']['programs']['att']
            for label,extra in epochs.items():link(label,[wrap,*extra])
    shared=list(addresses['base']);natural=addresses['natural'];assert all(k in natural for k in shared)
    groups={kind:[k for k in shared if k.startswith('.cs_') and bool(natural[k][2]&4)==execute] for kind,execute in [('code',True),('data',False)]}
    records={}
    for axis,other in [('code','data'),('data','code')]:
        keys=groups[axis];assert keys
        def identical(left,right):return sum(addresses[left][k]==addresses[right][k] for k in keys)
        records[axis]=dict(count=len(keys),unaffected_axis=identical('natural',other),both_vs_axis=identical('both',axis),matched_baseline_original=identical('base','natural'),matched_baseline_after=identical('base',axis))
    # Only use these contrasts to distinguish code from data when orthogonality is confirmed in the final executable.
    crossed=all(v['count']==v['unaffected_axis']==v['both_vs_axis'] and v['matched_baseline_after']>v['matched_baseline_original'] for v in records.values())
    save('placement',dict(complete=True,crossed=crossed,axes=records,addresses=addresses,images=images,scope='Diagnostic links on the canonical operand getter; existing source and the loaded archive stay fixed in natural, code, data, both.'))
    for tag in ('compact','natural','code','data','both'):
        assert addresses[tag]['.text']==addresses['base']['.text'] and addresses[tag]['.rodata']==addresses['base']['.rodata']
    labels=list(images);fx=FixedProgram(w,'att',save,tuple(labels));times={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for name,engine,mode in [('putty-32-0.85','private',1),('libjpeg-pe32-sse2','private',1),('libjpeg-pe32-sse2','capstone',2),('libjpeg-pe32-avx2','capstone',2)]:
        if name in meta['sets']:data,index,bits=w/'libjpeg-pe32.text',w/(name+'.tsv'),'32'
        else:_,data,index,bits=cases[name+'/0']
        key='/'.join([name,engine,str(mode)]);pairs=[k+s for k in labels for s in ('','-copy')]
        def one(label,n):
            return list(map(int,get('setarch','x86_64','-R',fx.select(label),engine,str(mode),str(n),data,index,bits).split()))
        control={t:one(t,1) for t in pairs};assert len({tuple(v[2:]) for v in control.values()})==1
        n=max(1,math.ceil(14e6/min(v[0] for v in control.values())))
        expect=one('base',n)[2:];blocks=[];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        for i in range(21):
            rng.shuffle(pairs);block={}
            for t in pairs+pairs[::-1]:
                v=one(t,n);assert v[2:]==expect and min(v[:2])>0
                prev=block.get(t,[0,0]);block[t]=[v[0]+prev[0],v[1]+prev[1]]
            blocks.append(block)
        times[key]=dict(blocks=blocks,count=control['base'][2:],repetitions=n);save('placement-times',times)
    save('complete',dict(verified=True,crossed=crossed,workloads=list(times),source=nodes))

