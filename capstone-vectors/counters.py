import math,os,random,subprocess as sp

def profile(r,w,fx,programs,save):
    from probe import hardware
    groups={}
    names=['code','natural','both','data']
    with hardware(r,w,save) as (supported,count):
        if 'work' not in supported:
            save('counter-windows',dict(eligible=False,groups={},reason='The active/idle smoke window has no verified instruction counter on this host.'))
            return
        for key,(buf,index,bits) in programs.items():
            def args(tag,n):return [fx.select(tag),'private','1',str(n),buf,index,str(bits)]
            example=list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',*args('code',1)]).split()))
            assert example[2]>1000 and min(example[:2])>0
            reps=max(1,math.ceil(38e6/example[0]));reference=None;result={}
            for group,events in supported.items():
                blocks=[];rng=random.Random(key+group+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
                for i in range(15):
                    pairs=names.copy();rng.shuffle(pairs);row={t:{ev:0 for ev in events} for t in names}
                    for tag in pairs+pairs[::-1]:
                        ok,observed,out,diag=count(events,args(tag,reps))
                        if not ok:
                            result[group]=dict(valid=False,diagnostic=diag);break
                        vals=list(map(int,out.split()))
                        if reference is None:reference=vals[2:]
                        assert vals[2:]==reference and vals[2]==reps*example[2],(key,vals,reference,example,reps)
                        for ev,n in observed.items():row[tag][ev]+=n
                    if group in result:break
                    blocks.append(row)
                if group not in result:result[group]=dict(valid=True,blocks=blocks,events=events)
            groups[key]=dict(repetitions=reps,processed=example[2],output=reference,events=result)
            save('counter-windows',dict(eligible=True,groups=groups))

