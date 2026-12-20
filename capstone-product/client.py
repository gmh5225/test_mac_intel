"""Two release workers with matched shared engines. Time RPC and worker execution separately."""
from pathlib import Path
import os,time,json,random,hashlib,sys,statistics,shutil,contextlib,tempfile
nw=Path(os.environ['NW'])
root=Path(__file__).resolve().parent
t=Path(os.environ.get('WORKER_INPUT',root/'local'))
out=Path(os.environ.get('WORKER_EVIDENCE',t))
linux=sys.platform=='linux'
if not linux:import psutil
suffix='.so' if linux else '.dylib'
def cpu(c):
    if linux:return time.clock_gettime_ns((~c.process.pid << 3) | 2)
    w=c.proc.cpu_times()
    return round((w.user+w.system)*1e9)
if linux:
    cores=os.sched_getaffinity(0)
    os.sched_setaffinity(0,{min(cores)})
sys.path.insert(0,str(nw/'tools/neverd-worker/tests'))
from transport_test import Client
def dig(data):return hashlib.sha256(data).hexdigest()
def save(k,data) :(out/('worker-'+k+'.json')).write_text(json.dumps(data,indent=2)+'\n')
def launch(d,stage):
    side=d/stage
    side.mkdir(exist_ok=True)
    lib=side/('libneverd'+suffix)
    worker=side/'neverd-worker'
    if not lib.exists():os.link(t/(stage+suffix),lib)
    os.link(t/(stage+'.worker'),worker)
    if linux:
        os.environ['LD_LIBRARY_PATH']=str(side)
    else:
        os.environ['DYLD_LIBRARY_PATH']=str(side)
        os.environ['DYLD_PRINT_LIBRARIES']='1'
    c=Client(str(worker))
    c.worker=worker
    c.stage=stage
    if linux:
        maps=Path('/proc/'+str(c.process.pid)+'/maps').read_text()
        paths={line.split(None,5)[5] for line in maps.splitlines() if 'libneverd.so' in line}
        assert paths=={str(lib)},paths
        assert Path('/proc/'+str(c.process.pid)+'/exe').resolve()==worker.resolve()
    else:c.proc=psutil.Process(c.process.pid)
    c.lib=lib
    return c
def call(c,op,params):
    msg=c.call(op,params,timeout=240)
    assert msg['status']=='ok',(op,params,str(msg)[:430])
    return msg['payload']
def loop(c,op,payloads,reps):
    before=cpu(c)
    start=time.perf_counter_ns()
    results=[]
    for j in range(reps):
        for p in payloads:
            result=call(c,op,p)
            if j==reps-1:results.append(result)
    wall=time.perf_counter_ns()-start
    cpu_ns=cpu(c)-before
    encoded=json.dumps(results,sort_keys=True).encode()
    count=sum(len(x.get('items',x.get('lines',[])))for x in results)
    if op in ('disasm','listing'):assert count,(op,payloads,encoded[:260])
    return [cpu_ns,wall,len(encoded),reps,dig(encoded),count]
def test(temp,stages):
    proofs={}
    blocks={}
    data=json.loads((t/'inputs/samples.json').read_bytes())
    info=json.loads((out/'base-verify.json').read_bytes())['records']
    firsts={}
    raw={}
    try:
        clients=[]
        for stage in stages:clients.append(launch(temp,stage))
        r=random.Random(7218)
        for name in ['libmvec-amd64','putty-pe32','avcodec-pe32','openblas-i386-core2','arm64-ls','ppc64el-ls','mips64el-ls','riscv64-ls','arm-ls','putty-amd64','openblas-i386-nehalem']:
            sample=data[name]
            fname=t/'inputs'/(name+sample['extension'])
            assert dig(fname.read_bytes())==sample['binary']
            for c in clients:
                call(c,'open',dict(path=str(fname),read_only=True,analysis=False))
            good=[int(k) for k,v in info[name]['0'].items() if v['rows'] and not v['error']]
            starts=sorted(good,key=lambda a:-info[name]['0'][str(a)]['rows'])[:2]
            assert starts,name
            jobs=[('disasm',[dict(address=hex(a),limit=160)for a in starts]),('bytes',[dict(address=hex(starts[0]),size=128)])]
            if name in ('putty-pe32','putty-amd64','libmvec-amd64','arm64-ls','ppc64el-ls'):
                for limit in (1,16,512):
                    jobs.append(('disasm-'+str(limit),[dict(address=hex(a),limit=limit)for a in starts]))
            if name in ('libmvec-amd64','arm64-ls','mips64el-ls','ppc64el-ls','riscv64-ls'):
                jobs.append(('listing',[dict(address=hex(starts[0]),before=0,after=40)]))
            for op,payloads in jobs:
                key=name+'/'+op
                op=op.split('-')[0]
                cold=[loop(c,op,payloads,1)for c in clients]
                firsts[key]=cold
                assert cold[0][4:]==cold[1][4:],(key,cold)
                init=[loop(c,op,payloads,3)for c in clients]
                assert init[0][4:]==init[1][4:],(key,init)
                reps=max(4,min(128,round(3*12000000/max(min(v[0] for v in init),1))))
                rounds=[]
                labels=[0,1,2,3]
                for j in range(int(os.environ.get("WROUNDS",12))):
                    if j%2==0:r.shuffle(labels)
                    else:labels.reverse()
                    v={}
                    for label in labels:
                        c=clients[label%2]
                        x=loop(c,op,payloads,reps)
                        assert x[4:]==init[0][4:] and x[0]>0,(key,label,init,x)
                        v[label]=x
                    rounds.append(v)
                raw[key]=dict(requests=payloads,blocks=rounds)
                summary={}
                for i,clk in enumerate(['cpu','wall']):
                    def effect(values):return round(statistics.median(values),3)
                    pct=[100*((b[0][i]+b[2][i])/(b[1][i]+b[3][i])-1) for b in rounds]
                    ctrls=[effect(100*(b[q][i]/b[q+2][i]-1) for b in rounds)for q in (0,1)]
                    times=[effect(b[q][i]/reps/len(payloads) for b in rounds for q in keys)for keys in ((0,2),(1,3))]
                    summary[clk]=dict(pct=effect(pct),positive=sum(x>0 for x in pct),control=ctrls,ns=times)
                print(key,summary['cpu']['pct'],summary['wall']['pct'],init[0][-1],flush=True)
                blocks[key]=summary
                save('warm',raw);save('summary',blocks);save('first',firsts)
    finally:
        for c in clients:
            c.close(timeout=120)
            if not linux:
                (out/('worker-dyld-'+c.stage+'.log')).write_bytes(c.logs)
                assert os.fsencode(c.lib) in c.logs,(c.lib,bytes(c.logs)[-170:])
            proofs[c.stage]=dict(sdk=dig(c.lib.read_bytes()),worker=dig(c.worker.read_bytes()))
        save('images',proofs)
with tempfile.TemporaryDirectory(dir=t) as tmp:test(Path(tmp),('base','entry'))
