import hashlib,os,subprocess as sp,sys,platform,random,shutil,json
from pathlib import Path
from statistics import median
root=Path(__file__).resolve().parent

def paired(out,images,folder,kind='',rounds=12,pin=True):
    out=Path(out)
    folder=Path(folder)
    path=folder.parent / ('live-sdk'+images['base'].suffix)
    if pin:
        cores=os.sched_getaffinity(0)
        os.sched_setaffinity(0,{min(cores)})
    def save(name,v):
        dst=out/(kind+name+'.json')
        dst.write_text(json.dumps(v,sort_keys=True)+'\n')
        return dst
    def invoke(tag,op,plan=None):
        lib=images[tag.split('-')[0]]
        if pin:shutil.copyfile(lib,path)
        args=[sys.executable,root/'compare.py',path if pin else lib,folder,kind+op]
        if pin:args=['setarch',platform.machine(),'-R',*args]
        if plan:args.append(plan)
        return json.loads(sp.check_output(args,text=True))
    try:
        records={}
        for tag in ('base','entry','entry','base'):
            v=invoke(tag,'verify')
            save(tag+'-verify',v)
            if not records:records=v['records']
            assert records==v['records'],[k for k in records if records[k]!=v['records'][k]]
        assert len(records)==11
        if kind:
            assert sum('7' in v and v['7']['rows']>0 for v in records.values())>=3
        cal={tag:invoke(tag,'cal') for tag in images}
        save('cal',cal)
        assert cal['base']['records']==cal['entry']['records']
        assert cal['base']['sizes']==cal['entry']['sizes']
        reps={k:max(v['timing'][k][3]for v in cal.values()) for k in cal['base']['timing']}
        assert reps
        plan=save('plan',reps)
        labels=['base','entry','base-copy','entry-copy']
        rng=random.Random(platform.node()+os.getenv('GITHUB_RUN_ID','')+kind)
        blocks=[]
        for j in range(rounds):
            if j%2==0:rng.shuffle(labels)
            else:labels.reverse()
            block={}
            for tag in labels:
                v=invoke(tag,'measure',plan)
                assert v['records']==cal['base']['records'] and v['sizes']==cal['base']['sizes']
                assert set(v['timing'])==set(reps)
                block[tag]=dict(t=v['timing'],first=v['first'])
            blocks.append(dict(order=list(labels),values=block))
            save('timings',blocks)
            print(kind or 'raw','block',len(blocks),len(reps),flush=True)
        return dict(rounds=len(blocks),groups=len(reps),records=hashlib.sha256(json.dumps(records,sort_keys=True).encode()).hexdigest())
    finally:
        if pin:
            path.unlink(missing_ok=True)
            os.sched_setaffinity(0,cores)

if __name__=='__main__':
    t=root/'local'
    images={k:t/(k+'.dylib') for k in ('base','entry')}
    for k in ('','pages'):
        print(paired(t,images,t/'inputs',k,int(sys.argv[1]),False),flush=True)
