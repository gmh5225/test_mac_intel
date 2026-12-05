from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');img={};counts={};verified={}
    names=('putty-32-0.85','cpython-pe32','libssl3t64-i386','jpeg-avx2-i386','libmvec-amd64','putty-64-0.85')
    data={k:cases[k+'/0'] for k in names if k+'/0' in cases}
    if 'cpython-pe32' not in data:
        import io,struct,zipfile
        ref=rd(r/'extensions.json');raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert hashlib.sha256(raw).hexdigest()==ref['package']
        q=ref['modules']['python312.dll']
        with zipfile.ZipFile(io.BytesIO(raw)) as zp:member=zp.read('python312.dll')
        assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<IIII',member,ent+8);f=w/'whole-python312.text';f.write_bytes(member[at:at+size]);assert sha(f)==q['text_sha256'] and size==q['bytes'];ix=w/'whole-python312.tsv';ix.write_text('0 %d %d'%(size,q['base'])+chr(10));assert ix.read_bytes().splitlines()==[b'0 %d %d'%(size,q['base'])];data['cpython-pe32']=(0,f,ix,'32')
    assert set(data)==set(names),data.keys()
    assert get('git','-C',r.parent/'iced-source','rev-parse','HEAD')==m['iced_revision']
    frozen=w/'standalone-intel';run('clang++','-std=c++17','-O3','-DNDEBUG',r/'intel-only.cpp',ice_lib,*flags,'-o',frozen)
    frozen.chmod(0o555);identity=(frozen.stat().st_ino,frozen.stat().st_size,sha(frozen));syms={l.split()[-1] for l in get('nm','--defined-only',frozen).splitlines() if l.split()}
    assert 'iced_run' in syms and not {'cs_open','cs_disasm_iter','X86_disasmIterText'}.intersection(syms)
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'intel-driver.cpp','-o',w/'intel.o')
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        out=w/('panel-'+tag);run('clang++',w/'intel.o',lib,ice_lib,*flags,'-o',out)
        shutil.copyfile(out,w/(out.name+'-copy'));img[tag]=dict(archive=sha(lib),exe=sha(out))
        o={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':base_objects=o
        changed=sorted(n for n in set(o)|set(base_objects) if o.get(n)!=base_objects.get(n))
        if tag=='records':
            assert {'X86DisassemblerDecoder.c.o','cs.c.o'} <= set(changed),changed
        tool=w/'option-transitions'
        run('clang','-std=c11','-O2','-I',base/'include',r/'transitions.c',lib,'-lm','-o',tool)
        options=[list(map(int,line.split())) for line in get(tool).splitlines()]
        assert len(options)==2 and all(row[3]==25200 for row in options)
        if tag=='base':original_options=options
        assert options==original_options,(tag,options,original_options)
        save('transitions-'+tag,options)
        save('changed-'+tag,changed)
        from public_clients import link
        link(r,w,base,lib,flags,tag,save)
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    left=w/'base.so';right=w/'records.so'
    unit=w/'complete-iter';run('clang++','-O2','-std=c++17','-I',base/'include',r/'intel-equivalence.cpp','-ldl','-o',unit)
    checked={'guarded':list(map(int,get(unit,left,right).split()))};save('intel-equivalence',checked)
    assert checked['guarded'][0]>1000000
    hooks=w/'callback';run('clang++','-O2','-std=c++17','-I',base/'include',r/'callback.cpp','-ldl','-o',hooks)
    trace=json.loads(get(hooks,left,right));assert trace['cases']==396 and trace['callbacks']>0
    save('abi-hooks',trace)
    public=w/'public-records';run('clang++','-O2','-std=c++17','-I',base/'include',r/'public-records.cpp','-ldl','-o',public)
    for name,(_,f,ix,bits) in data.items():
        checked[name]={'matched_ranges':list(map(int,get(unit,left,right,f,ix,bits).split())),'full_text':json.loads(get(public,left,right,f,bits))}
        assert checked[name]['matched_ranges'][1]>0 and checked[name]['full_text']['complete_record_comparisons']>1000
        save('intel-equivalence',checked)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});isa=platform.machine();fixed=FixedProgram(w,'panel',save);times={}
    for name,(_,f,ix,width) in data.items():
        for mode in (0,1,2):
            key=name+'/'+str(mode);engines=['iced']+(['fast'] if mode else [])
            labels=[tag+'/'+eng+copy for tag in spec for eng in ('capstone','private') for copy in ('','-copy')]+[eng+copy for eng in engines for copy in ('','-copy')]
            def read(label,reps):
                main=label.removesuffix('-copy');copy=label[len(main):]
                tag,eng=main.split('/') if '/' in main else (None,main)
                exe=fixed.select(tag+copy) if tag else frozen
                rec=list(map(int,get('setarch',isa,'-R',exe,eng,str(mode),str(reps),f,ix,width).split()))
                assert len(rec)==6 and min(rec[:2])>0,rec
                return rec
            single={k:read(k,1) for k in labels}
            assert len({tuple(rec[2:5]) for rec in single.values()})==1,(key,single)
            assert len({rec[5] for k,rec in single.items() if '/' in k})==1,(key,single)
            reps=max(1,math.ceil(5e6/min(rec[0] for rec in single.values())));truth={k:read(k,reps)[2:] for k in labels}
            blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
            for _ in range(15):
                rng.shuffle(labels);z={}
                for k in labels+labels[::-1]:
                    v=read(k,reps);assert v[2:]==truth[k];slot=z.setdefault(k,[0,0]);slot[0]+=v[0];slot[1]+=v[1]
                blocks.append(z)
            times[key]=dict(inputs=single,blocks=blocks,repetitions=reps);save('timings',times)
    assert identity==(frozen.stat().st_ino,frozen.stat().st_size,sha(frozen))
    from public_samples import check_public
    check_public(r,w,base,cases,save,isa)
    save('complete',dict(complete=True,source=spec,run=os.environ['GITHUB_RUN_ID'],isa=isa,rows=len(times),immutable=identity,iced=m['iced_revision'],inputs={k:[sha(f),sha(ix),width] for k,(_,f,ix,width) in data.items()},archive=sha(ice_lib),images=img))
