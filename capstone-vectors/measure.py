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
    parent=rd(r/'array-parent.json')
    assert parent['source']['commit']==m['checkout_commit']==q['parent']==rd(r/'minimal.json')['parent']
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
    import shlex
    sys.path.insert(0,str(r))
    from training import fetch
    programs=fetch(r,w)
    assert len(programs)==5 and all(v['arch'] not in ('32','64')for v in programs)
    save('foreign-corpus',programs)
    patch=r/'candidate.patch'
    assert q['sha256']==sha(patch)
    run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree').strip()==q['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    commands=rd(build/'compile_commands.json')
    core,=[c for c in commands if Path(c['file']).name=='cs.c']
    command=shlex.split(core['command']);command=command[:command.index('-o')]
    assert '-DCAPSTONE_X86_FIXED_BATCH' in command
    run(*command,'-I',base,'-c',r/'foreign-array.c','-o',w/'foreign-array.o')
    (w/'bulk_shared.h').write_text((r/'bulk.cpp').read_text().split('static void plan(')[0])
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-I',w,'-c',r/'non-x86-replay.cpp','-o',w/'replay.o')
    exes={};symbols={}
    for label in ('before','after'):
        exe=w/label;exes[label]=exe
        pair=[w/'foreign-array.o',lib] if label=='before' else [lib,w/'foreign-array.o']
        run('clang++',w/'replay.o','-Wl,--start-group',*pair,'-Wl,--end-group','-no-pie','-o',exe)
        rows=[line.split() for line in get('nm','-an',exe).splitlines()]
        symbols[label]={z[2]:z[0] for z in rows if len(z)==3 and z[2]in ('cs_disasm','cs_disasm_default','full_foreign_array','cs_decode_full_insn')}
        assert len(symbols[label])==4
    assert symbols['before']!=symbols['after'],symbols
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    save('linked-routes',dict(programs={k:sha(v) for k,v in exes.items()},symbols=symbols,source=q,library=sha(lib),cpu=get('lscpu')))
    timing={};fields={}
    for v in programs:
        name,guest=v['name'],v['arch'];f=w/(name+'.text');rg=w/(name+'.ranges')
        assert sha(f)==v['text_sha256']
        for detail in (0,1):
            k=name+'/'+str(detail)
            def invoke(tag,action,reps):
                layout,method=tag.split('/')
                vals=list(map(int,get('setarch',os.uname().machine,'-R',exes[layout],action,guest,f,rg,str(detail),str(reps),method).split()))
                assert len(vals)==16 and vals[4]+vals[5]==v['bytes']*reps
                return vals
            tags=[layout+'/'+method for layout in exes for method in ('public','generic','foreign')]
            oracle=invoke('before/public','oracle',1)[2:7];audits={t:invoke(t,'audit',1)[2:]for t in tags}
            assert len({tuple(x)for x in audits.values()})==1 and all(x[:5]==oracle for x in audits.values())
            fields[k]=dict(oracle=oracle,record=audits['before/public'],variants=tags);save('all-records',fields)
            samples=[invoke(t,'time',1)for t in tags];n=max(1,round(18_000_000/min(v[0]for v in samples)))
            expected=invoke(tags[0],'time',n)[2:];blocks=[];rng=random.Random('foreign-array-distinguish/'+k)
            for unused in range(25):
                order=tags.copy();rng.shuffle(order);block={}
                for tag in order+order[::-1]:
                    vals=invoke(tag,'time',n);assert vals[2:]==expected and min(vals[:2])>0
                    entry=block.setdefault(tag,[0,0]);entry[0]+=vals[0];entry[1]+=vals[1]
                blocks.append(block)
            timing[k]=dict(reps=n,cycles=blocks);save('route-times',timing)
    assert len(fields)==len(timing)==10
    save('complete',dict(complete=True,count=10,source=q,neverd=m['neverd']))
finally:
    count=sum(z.stat().st_size for z in w.rglob('*')if z.is_file()and not z.is_symlink())
    shutil.rmtree(w);save('cleanup',dict(bytes=count,removed=not w.exists()))

