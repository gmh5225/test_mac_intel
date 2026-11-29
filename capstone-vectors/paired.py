"""Compare the two subject sets in alternating blocks on the very same CPU and executable images."""
import json,math,os,platform,random,shutil,subprocess as sp

def compare(r,w,stages,arch,save,cases,images,pads,delta,sources):
    from three_path import FixedProgram as Three
    from fixed_program import FixedProgram as Five
    expected=json.loads((r/'original-images.json').read_bytes())
    for tag in ['base','header','fused']:
        assert images[tag]['elf']==expected[arch][tag],(tag,arch,images[tag]['elf'],expected[arch][tag])
    for tag in stages+('header',):
        shutil.copyfile(w/('score-'+tag),w/('score-'+tag+'-copy'))
    for tag in ('base','header','fused'):
        for suffix in ('','-copy'):
            os.link(w/('score-'+tag+suffix),w/('group-'+tag+suffix))
    broad=Three(w,'group',save)
    placed=Five(w,'score',save)
    cpu=sp.check_output(['lscpu'],text=True)
    selected=('putty-32-0.85/2','jpeg-avx2-i386/2','openssl-expanded/1')
    save('cpu',dict(lscpu=cpu,affinity=sorted(os.sched_getaffinity(0))))
    def take(fixed,tag,record,reps):
        stage,engine,copy=tag
        mode,data,idx,bits=record
        cmd=['setarch',arch,'-R',fixed.select(stage+copy),engine,str(mode),str(reps),data,idx,bits]
        return list(map(int,sp.check_output(cmd,text=True).split()))
    timed={}
    for case in selected:
        record=cases[case]
        groups={'broad':(broad,[(s,e,c)for s in ('base','header','fused')for e in ('capstone','private','iced','fast')for c in ('','-copy')]),'placed':(placed,[(s,e,c)for s in stages for e in ('private','capstone')for c in ('','-copy')])}
        results={};randoms={};checks={}
        for label,(fixed,tags)in groups.items():
            once={t:take(fixed,t,record,1)for t in tags}
            assert len({tuple(row[2:5])for row in once.values()})==1
            reps=max(1,math.ceil(5e6/min(row[0]for row in once.values())))
            if case=='putty-32-0.85/2':assert reps==1
            check={t:take(fixed,t,record,reps)[2:]for t in tags}
            assert all(check[t]==check[('base',t[1],'')]for t in tags)
            results[label]=dict(repetitions=reps,checks={s+'/'+e+c:v for (s,e,c),v in check.items()},blocks=[])
            checks[label]=check
            randoms[label]=random.Random(('three linked subjects 'if label=='broad'else'evex ELF placement ')+case)
        for i in range(19):
            for label in (('broad','placed') if i%2==0 else ('placed','broad')):
                fixed,tags=groups[label];randoms[label].shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    sample=take(fixed,tag,record,results[label]['repetitions'])
                    assert min(sample[:2])>0 and sample[2:]==checks[label][tag]
                    row=block.setdefault(tag[0]+'/'+tag[1]+tag[2],[0,0]);row[0]+=sample[0];row[1]+=sample[1]
                results[label]['blocks'].append(block)
        timed[case]=results;save('paired',timed)
    save('complete',dict(complete=True,cpu=cpu,isa=arch,reps=len(timed),source=sources,delta=delta,padding=pads,hashes={k:x['elf']for k,x in images.items()}))

