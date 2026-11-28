from pathlib import Path
import hashlib,itertools,json,math,os,platform,random,shutil,statistics,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;p=r.parent
e=p/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_text())
q=rd(r/'tree.json');m=rd(r/'experiment.json');dev=m['neverd'];base=p/'source';root=p/'neverd-config';ice=p/'iced-source'
def save(name,value):
    f=e/(name+'.json');temp=f.with_suffix('.tmp');temp.write_text(json.dumps(value,indent=2)+'\n');temp.replace(f)
def get(*args,**kwargs):return sp.check_output(args,text=True,**kwargs)
def run(*args,**kwargs):sp.run(args,check=True,**kwargs)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def interval(values):
    x=sorted(values);n=len(x)
    def rank(q):
        return next(k for k in range(1,n+1) if 40*sum(math.comb(n,i)*k**i*(n-k)**(n-i) for i in range(n//2+1,n+1))>=q*n**n)-1
    return [statistics.median(x),x[rank(1)],x[rank(39)]]
w=Path(tempfile.mkdtemp());project=w/'project';build=w/'build';ad=w/'adapter'
try:
    assert get('git','-C',base,'rev-parse','HEAD').strip()==m['checkout_commit'] and get('git','-C',base,'write-tree').strip()==m['checkout_tree']
    assert get('git','-C',root,'rev-parse','HEAD').strip()==dev
    assert get('git','-C',ice,'rev-parse','HEAD').strip()==m['iced_revision']
    assert all(sha(r/f)==v for f,v in m['drivers'].items())
    (project/'third_party').mkdir(parents=True);(project/'third_party/capstone').symlink_to(base)
    (project/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
    (project/cm).write_bytes(sp.check_output(['git','-C',root,'show',dev+':'+cm]))
    v=get('git','-C',root,'show',dev+':CMakeLists.txt')
    (project/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Layers LANGUAGES C CXX)\n'+v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')])
    run('cmake','-G','Ninja','-S',project,'-B',build,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
    run('cmake','--build',build,'--target','capstone_static','--parallel','4');lib,=build.rglob('libcapstone.a')
    files={Path(c['file']).name for c in rd(build/'compile_commands.json')};assert {'MipsMapping.c','AArch64Mapping.c','ARMMapping.c','X86Sse64Output.c'}<=files and 'X86PublicOutput.c' not in files
    ad.mkdir()
    for f in ('Cargo.lock','iced.rs'):shutil.copyfile(r/f,ad/f)
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ice)))
    run('cargo','build','--release','--locked',cwd=ad)
    ice_lib=ad/'target/release/libiced_compare.a'
    driver=(r/'driver.cpp').read_text();mark='Result timed=run(reps);';assert driver.count(mark)==1
    (w/'driver.cpp').write_text('#include <valgrind/callgrind.h>\n'+driver.replace(mark,'CALLGRIND_START_INSTRUMENTATION; CALLGRIND_ZERO_STATS; Result timed=run(reps); CALLGRIND_DUMP_STATS_AT("measure"); CALLGRIND_STOP_INSTRUMENTATION;'))

    flags=['-lpthread','-lm']+(['-framework','Security','-framework','CoreFoundation','-liconv']if sys.platform=='darwin'else['-ldl','-no-pie'])
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp','-o',w/'driver.o')
    for f in ('pe_panels.py','pdata.py','pe-images.json'):shutil.copyfile(r/f,w/f)
    trees={'base':q,'lane':rd(r/'lane.json'),'word':rd(r/'word.json')};images={}
    for tag,fix in trees.items():
        run('git','-C',base,'restore','--source=HEAD','--staged','--worktree','--','.')
        if tag!='base':
            patch=r/(tag+'.patch');assert fix['parent']==q['commit'] and sha(patch)==fix['sha256']
            run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree').strip()==fix['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/tag)
        images[tag]=dict(binary=sha(w/tag),archive=sha(lib))
        if tag=='base':run('clang++','-O2','-std=c++17','-I',base/'include',r/'panels.cpp',lib,'-o',w/'panels')
    sys.path.insert(0,str(w));import pe_panels
    name,bits,f,spans,spec=next(row for row in pe_panels.prepare(w)if row[1]==32)
    txt=w/'whole.tsv';txt.write_text(''.join(' '.join(map(str,z))+chr(10) for z in spans))
    assert sha(f)==m['provenance'][name]['text_sha256'] and sha(txt)==m['provenance'][name]['extent_sha256']
    paths={'whole':txt,'fixed':w/'fixed.tsv','other':w/'other.tsv'}
    part=list(map(int,get(w/'panels',f,txt,paths['fixed'],paths['other'],r/'opcodes.txt').split()))
    assert part[1]>33098 and sum(part[:2])==282909 and part[-1]==3,part
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    rows={};host=dict(isa=platform.machine(),clean_source=trees,images=images,driver=sha(w/'driver.cpp'),iced=m['iced_revision'],version=get('valgrind','--version').strip(),partition=part,panels={k:sha(v)for k,v in paths.items()})
    from branches import index,rank
    assemblies={k:index(w/k) for k in trees};sites={}
    save('host',host)
    for panel,path in paths.items():
        for mode in (1,2):
            labels=[('base','private'),('lane','private'),('word','private'),('base','fast')]
            if panel=='whole':labels.append(('base','capstone'))
            check={}
            for tree,engine in labels:
                key=panel+'/'+str(mode)+'/'+tree+'/'+engine;raw=w/'counter.epoch'
                args=[w/tree,engine,str(mode),'1',f,path,str(bits)]
                native=list(map(int,get(*args).split()))[2:]
                emulated=list(map(int,get('valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(raw),'--log-file='+str(w/'valgrind.log'),*args).split()))[2:]
                assert native==emulated,(key,native,emulated)
                check.setdefault('bound',native[:3]);assert native[:3]==check['bound']
                if engine!='fast':assert native==check.setdefault('cs',native)
                assert native[0]+native[1]=={'whole':sum(part[:2]),'fixed':part[1],'other':part[0]}[panel]
                files=list(w.glob(raw.name+'*'));dump,=[v for v in files if 'Client Request: measure' in v.read_text(errors='replace')]
                lines=dump.read_text(errors='replace').splitlines();events=next(l.split()[1:]for l in lines if l.startswith('events:'))
                totals=next(list(map(int,l.split()[1:]))for l in lines if l.startswith('summary:'));totals.extend([0]*(len(events)-len(totals)))
                assert {'Ir','Dr','Dw','I1mr','D1mr','D1mw','Bc','Bcm','Bi','Bim'}<=set(events) and len(events)==len(totals) and totals[0]>native[0]
                sites[key]=rank(lines,events,assemblies[tree]);save('branch-sites',sites)
                if panel=='whole' and mode==2 and engine=='private':assert sites[key]['X86_reg_access']['hot']
                rows[key]=dict(result=native,events=dict(zip(events,totals)));save('event-costs',rows)
                for v in files:v.unlink()
    assert len(rows)==26
    save('complete',dict(complete=True,host=host,count=len(rows)))

finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
