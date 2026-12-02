"""Time the shipped public API and two checked dispatchers on preserved instruction boundaries."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
stages=('base','entry','fused')
def get(*args):return sp.check_output(args,text=True).strip()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def partition(work,trace,cases,counts):
    dataset={};proof={};labels=('fixed','ordinary','prefix')
    for name in ('putty-32-0.85','openssl-ifma','libmvec-amd64'):
      for mode in (1,2):
        case=name+'/'+str(mode);_,binary,idx,bits=cases[case]
        raw=get(trace,binary,idx,str(mode),bits);lines=iter(raw.splitlines());groups={k:[]for k in labels+('split',)}
        n={k:[0,0]for k in labels}
        for original in idx.read_text().splitlines():
            o,l,ip=map(int,original.split());marker=next(lines).split()
            assert marker[0]=='extent' and list(map(int,marker[1:]))==[o,l,ip]
            pos=0;start=0;prev=None
            def flush():
                row=[o+start,pos-start,ip+start];assert row[1]>0
                groups[prev].append(row);groups['split'].append(row)
            while pos<l:
                k,at,length,address,ok=map(int,next(lines).split());label=labels[k]
                assert at==o+pos and address==ip+pos and 0<length<=min(15,l-pos) and ok in (0,1)
                if prev!=label:
                    if prev is not None:flush()
                    prev=label;start=pos
                n[label][1-ok]+=1;pos+=length
            flush()
        assert next(lines,None) is None
        row=counts[case];total=[sum(x[i]for x in n.values())for i in (0,1)]
        assert total==row[:2] and n['fixed']==[sum(row[3:7]),0] and all(sum(x)>0 for x in n.values()),(case,n,row)
        doc=proof[case]={'binary':sha(binary),'original':sha(idx),'trace':hashlib.sha256(raw.encode()).hexdigest(),'groups':{}}
        for cohort in ('whole','split',*labels):
            f=idx
            if cohort!='whole':
                f=work/(name+'-'+str(mode)+'-'+cohort+'.idx')
                f.write_text(''.join('%d %d %d\n'%tuple(x) for x in groups[cohort]))
            key=case+'/'+cohort
            accepted,failed=n.get(cohort,total);dataset[key]=(binary,f,bits,mode,accepted,failed)
            doc['groups'][cohort]=dict(records=[accepted,failed],ranges=len(f.read_text().splitlines()),index=sha(f))
    return dataset,proof
def group(r,w,src,build,lib,iced,flags,save,manifest,cases):
    cfg=json.loads((r/'source.json').read_bytes());expect=json.loads((r/'expected-native.json').read_bytes());host=platform.machine()
    prefix=['setarch',host,'-R'];images={}
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    for st in stages:
        if st=='base':shutil.copyfile(w/'runner',w/'score-base')
        else:
            data=cfg[st];patch=r/(st+'.patch');assert sha(patch)==data['increment_sha256']
            get('git','-C',src,'apply','--index',patch);assert get('git','-C',src,'write-tree')==data['tree']
            rebuild();sp.run(['clang++',w/'driver.o',lib,iced,*flags,'-o',w/('score-'+st)],check=True)
        exe=w/('score-'+st);exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+st+'-copy'))
        images[st]=dict(archive=sha(lib),executable=sha(exe),commit=cfg[st]['commit'])
        if st in ('base','entry'):assert images[st]==expect[host][st],(st,images[st],expect)
    save('images',images)
    file=src/'arch/X86/X86Disassembler.c';orig=file.read_text()
    f='MCInst_setOpcode(instr, record & X86_PRIMARY_UID_MASK);';assert orig.count(f)==1
    anchor='#include "X86GenFixedPrimary.inc"';assert orig.count(anchor)==1
    try:
        file.write_text(orig.replace(anchor,anchor+'\nunsigned primary_completed;').replace(f,f+'\n\t++primary_completed;'));rebuild()
        cmd,=[row for row in json.loads((build/'compile_commands.json').read_bytes())if Path(row['file']).name==file.name]
        definitions=[f for f in shlex.split(cmd['command']) if f.startswith('-D')]
        tracer=w/'trace';get('clang','-std=gnu11','-O2',*definitions,'-I',src,'-I',src/'include',r/'partition.c',lib,'-lm','-o',tracer)
        rows,proof=partition(w,tracer,cases,expect[host]['counts'])
        save('cohorts',proof)
    finally:
        file.write_text(orig);get('git','-C',src,'update-index','--refresh');rebuild();assert sha(lib)==images['fused']['archive']
    subject=FixedProgram(w,'score',save);affinity=min(os.sched_getaffinity(0));os.sched_setaffinity(0,{affinity})
    seed=host+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);results={};tags=[k+suffix for k in stages for suffix in ('','-copy')]
    # CPU and elapsed time measure only decoding in the canonical unmodified score executable.
    for key,(binary,idx,bits,mode,good,bad) in rows.items():
        def call(tag,n):
            z=list(map(int,get(*prefix,subject.select(tag),'capstone',str(mode),str(n),binary,idx,bits).split()))
            assert len(z)==6 and z[2:4]==[good*n,bad*n],(key,tag,z,good,bad)
            return z
        a={s:call(s,1)for s in stages}
        assert len({tuple(x[2:])for x in a.values()})==1
        reps=max(1,math.ceil(7000000/min(x[0]for x in a.values())))
        truth=call('base',reps)[2:];blocks=[]
        for _ in range(19):
            order=tags.copy();rng.shuffle(order);block={}
            for st in order+order[::-1]:
                z=call(st,reps);assert z[2:]==truth
                prev=block.setdefault(st,[0,0]);prev[0]+=z[0];prev[1]+=z[1]
            blocks.append(block)
        results[key]=dict(repeats=reps,once=a['base'][2:],blocks=blocks)
    for case in proof:
        val=lambda name:results[case+'/'+name]['once'][3]
        assert val('whole')==val('split')==sum(val(k)for k in ('fixed','ordinary','prefix'))&((1<<64)-1),case
    save('timings',results);save('complete',dict(complete=True,source=cfg,host=host,rows=len(rows),seed=seed,affinity=affinity,neverd=manifest['neverd'],iced=manifest['iced_revision']))

