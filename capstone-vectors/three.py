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
    adapter=w/'gas-adapter';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1;cargo=cargo.replace('"intel"','"gas"')
    source=(r/'iced.rs').read_text();assert source.count('IntelFormatter')==3;source=source.replace('IntelFormatter','GasFormatter')
    source+=(r/'gas-smoke.rs').read_text();(adapter/'Cargo.toml').write_text(cargo);(adapter/'iced.rs').write_text(source);shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--release','--locked','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke,smoke
    run('cargo','build','--locked','--release',cwd=adapter);gas=adapter/'target/release/libiced_compare.a'
    save('gas',dict(iced=m['iced_revision'],rust=get('rustc','--version'),adapter=sha(adapter/'iced.rs'),features=cargo.split('features=[')[-1].split(']')[0],sample=[s for s in smoke.splitlines() if 'gas_example=' in s],library=sha(gas)))
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    frozen = w / 'iced-gas-reference'
    run('clang++', '-std=c++17', '-O3', '-DNDEBUG', r/'gas-only.cpp', gas, *flags, '-o', frozen)
    frozen.chmod(0o555)
    symbols={s.split()[-1] for s in get('nm','--defined-only',frozen).splitlines() if s.split()}
    assert 'iced_run' in symbols and not {'cs_disasm_iter','cs_open','X86_disasmIterText'}.intersection(symbols)
    frozen_id = (frozen.stat().st_ino, frozen.stat().st_size, sha(frozen))
    save('gas-control', dict(inode=frozen_id[0], size=frozen_id[1], sha256=frozen_id[2], driver=sha(r/'gas-only.cpp'), archive=sha(gas), path=str(frozen)))
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        target=w/('score-'+tag);run('clang++',w/'att.o',lib,gas,*flags,'-o',target);shutil.copyfile(target,w/(target.name+'-copy'))
        img[tag]=dict(source=node['tree'],exe=sha(target),archive=sha(lib))
        probe=w/'real-access'
        run('clang','-std=gnu11','-O2','-I',base/'include',r/'census.c',lib,'-lm','-o',probe)
        callback=w/'access-entry'
        macro=['-DX86_EXPLICIT_REGISTER_ACCESS'] if tag!='base' else []
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM',*macro,'-I',base,'-I',base/'include',r/'access-entry.c',lib,'-lm','-o',callback)
        run(callback)
        access_rows={}
        for name,(_,buf,ranges,bits) in data.items():
            for syntax in ('0','1'):
                access_rows[name+'/'+syntax]=get(probe,buf,ranges,str(bits),syntax).splitlines()[0].split()
        if tag=='base':access_control=access_rows
        assert access_rows==access_control
        save('access-'+tag,access_rows)
        if tag!='base':
            unit=w/'live-cache';run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/x86_encoding_accuracy.c',lib,'-lm','-o',unit);run(unit)
        if tag in ('base','entry','records'):
            wrap=[r/'att-counter.c','-Wl,--wrap=X86_tryAttScalarOutput','-Wl,--wrap=X86_tryAttVexOutput'] if tag=='records' else []
            run('clang','-shared','-fPIC','-O2','-I',base/'include',*wrap,'-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        if tag=='records':
            unit=w/'public-output';run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/x86_simple_output.c',lib,'-lm','-o',unit);run(unit)
    eq=w/'equivalence';run('clang++','-std=c++17','-O2','-I',base/'include',r/'att-equivalence.cpp','-ldl','-o',eq)
    evidence={}
    for key,params in [('domain',[])]+[(key,[f,ix,bits]) for key,(_,f,ix,bits) in data.items()]:
        shared=None
        for ref in ('base','entry'):
            check=list(map(int,get(eq,w/(ref+'.so'),w/'records.so',*params).split()));assert shared is None or check==shared;shared=check
        v=shared;assert len(v)==6 and v[0]>=v[1]>0 and v[2]>=v[3]>0 and v[4]>=v[5] and (key not in ('domain','libmvec-amd64','jpeg-avx2-i386') or v[5]>0)
        evidence[key]=dict(zip(('attempts','valid','calls','hits','vex_calls','vex_hits'),v));save('records',evidence)
        if params:
            miss=Path('att-misses.tsv');counts={line.split('\t')[0]:int(line.split('\t')[1]) for line in miss.read_text().splitlines()};miss.unlink();save('misses-'+key,dict(sorted(counts.items(),key=lambda item:-item[1])))

    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fixed=FixedProgram(w,'score',save);timings={}
    for key,(_,f,idx,bits) in data.items():
        for mode in (1,2):
            labels=[(tag,eng,copy) for tag in ('base','entry','records') for eng in ('capstone','iced','linked') for copy in ('','-copy')]
            def pick(t,n):
                tag,eng,copy=t
                program = frozen if eng == 'iced' else fixed.select(tag+copy)
                argument = 'iced' if eng == 'linked' else eng
                v=list(map(int,get('setarch',isa,'-R',program,argument,str(mode),str(n),f,idx,str(bits)).split()));assert len(v)==6 and min(v[:2])>0;return v
            first={t:pick(t,1) for t in labels};domain=first[labels[0]][2:5];assert all(v[2:5]==domain for v in first.values()),(key,mode,domain)
            reps=max(1,math.ceil(5e6/min(v[0] for v in first.values())));truth={t:pick(t,reps)[2:] for t in labels}
            for t,q in truth.items():
                assert q==truth[('entry',t[1],'')] and (t[1]!='linked' or q==truth[('entry','iced','')])
            blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key+str(mode))
            for _ in range(15):
                rng.shuffle(labels);z={}
                for t in labels+labels[::-1]:
                    v=pick(t,reps);assert v[2:]==truth[t];slot=z.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);slot[0]+=v[0];slot[1]+=v[1]
                blocks.append(z)
            timings[key+'/'+str(mode)]=dict(reps=reps,blocks=blocks);save('timings',timings)
    assert frozen_id == (frozen.stat().st_ino, frozen.stat().st_size, sha(frozen))
    save('gas-control-after', dict(inode=frozen_id[0], size=frozen_id[1], sha256=frozen_id[2]))
    save('complete',dict(complete=True,source=spec,images=img,workloads=len(timings),iced=m['iced_revision']))
