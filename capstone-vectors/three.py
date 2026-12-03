from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from writer_layout import capture

def group(r,w,src,build,lib,ice,flags,save,m,cases):
    assert platform.machine()=='aarch64'
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    spec=json.loads((r/'source.json').read_bytes())
    frozen=json.loads((r/'natural.json').read_bytes())
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    stages=('base','records');layouts={};archives={}
    def link(stage,archive,extra=()):
        exe=w/('att-'+stage);run('clang++',w/'att.o',archive,ice,*extra,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));layouts[stage]=capture(exe)
    for stage in stages:
        if stage=='records':
            patch=r/'records.patch';assert sha(patch)==spec[stage]['sha256']
            get('git','-C',src,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',src,'write-tree')==spec[stage]['tree']
        archive=w/(stage+'.a');shutil.copyfile(lib,archive);archives[stage]=archive;link(stage,archive)
        assert sha(archive)==frozen[stage]['archive'] and layouts[stage]['file']==frozen[stage]['program']
    a,b=(layouts[s]['sections'] for s in stages)
    assert set(a)==set(b)
    diffs={k:b[k][1]-a[k][1] for k in a if a[k][1]!=b[k][1]}
    assert sorted(diffs.values())==[-3072,-84,24,136,2540],diffs
    for suffix,kinds in [('code',('text',)),('data',('rodata',)),('both',('text','rodata'))]:
        for stage in stages:
            lines=[]
            for name,delta in diffs.items():
                if name.rsplit('_',1)[-1] not in kinds:continue
                n=delta if stage=='base' else -delta
                if n<=0:continue
                if name.endswith('_text'):
                    assert n%4==0;lines.extend([f'.section {name},"axR",%progbits',f'.fill {n//4},4,0xd503201f'])
                else:lines.extend([f'.section {name},"aR",%progbits',f'.zero {n}'])
            tag=stage+suffix;asm=w/(tag+'.s');obj=w/(tag+'.o')
            lines.append('.section .note.GNU-stack,"",%progbits');asm.write_text('\n'.join(lines)+'\n');run('clang','-c',asm,'-o',obj)
            link(tag,archives[stage],[obj])
    x,y=[layouts[s+'both'] for s in stages]
    # Named loadable sections have exactly the same addresses and sizes once every difference is compensated.
    pos=lambda l:{k:v[:2] for k,v in l['sections'].items()}
    assert pos(x)==pos(y),{k:(x['sections'].get(k),y['sections'].get(k)) for k in x['sections'] if x['sections'][k][:2]!=y['sections'][k][:2]}
    funcs=('cs_disasm_iter','X86_ATT_printInst','cs_decode_full_insn','decodeInstructionFull','X86_getInstruction')
    assert all(k in x['functions'] and k in y['functions'] for k in funcs)
    functions={k:{s:layouts[s]['functions'][k] for s in layouts} for k in funcs}
    save('placements',dict(differences=diffs,functions=functions,images={s:v['file'] for s,v in layouts.items()},sections={s:pos(v) for s,v in layouts.items()}))
    selected=FixedProgram(w,'att',save);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    rows={}
    for name,mode,api in [('putty-complete',1,'capstone'),('putty-complete',2,'capstone'),('putty-complete',1,'private'),('openssl-ifma',1,'capstone')]:
        key=api+'/'+name+'/'+str(mode);_,raw,idx,bits=cases[name+'/'+str(mode)];flags=['setarch',platform.machine(),'-R']
        def read(tag,n):return list(map(int,get(*flags,selected.select(tag),api,str(mode),str(n),raw,idx,bits).split()))
        tags=[s+k for s in layouts for k in ('','-copy')];one={t:read(t,1) for t in tags};assert len({tuple(v[2:]) for v in one.values()})==1
        reps=max(1,math.ceil(10e6/min(v[0] for v in one.values())));oracle=read('base',reps)[2:];blocks=[]
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        for _ in range(35):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                v=read(tag,reps);assert min(v[:2])>0 and v[2:]==oracle
                acc=block.setdefault(tag,[0,0]);acc[0]+=v[0];acc[1]+=v[1]
            blocks.append(block)
        rows[key]=dict(reps=reps,oracle=oracle,blocks=blocks);save('timings',rows)
    save('complete',dict(complete=True,source=spec,isa=platform.machine(),stages=list(layouts),cases=len(rows)))

