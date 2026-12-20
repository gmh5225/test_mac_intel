from pathlib import Path
import sys,os,json,hashlib,tempfile,subprocess as sp,time,shutil,statistics as st,resource,signal
nw=Path(os.environ['NW'])
root=Path(__file__).resolve().parent
tmp=Path(os.environ['WORKER_INPUT'])
out=Path(os.environ['WORKER_EVIDENCE'])
sys.path.insert(0,str(nw/'tools/neverd-gui/benchmarks'))
from startup_bench import validate_report
data=json.loads((tmp/'inputs/samples.json').read_bytes())
linux=sys.platform=='linux'
def sha(b):return hashlib.sha256(b).hexdigest()
def digest(obj):return sha(json.dumps(obj,sort_keys=True).encode())
def save(p,v):p.write_text(json.dumps(v,indent=2)+'\n')
def used():
    r=resource.getrusage(resource.RUSAGE_CHILDREN)
    return round((r.ru_utime+r.ru_stime)*1000,3)
first_rows={}
def launch(stage,name,mode='startup',tag=None,trace=False,timeout=180):
    stage=Path(stage)
    item=data[name]
    path=tmp/'inputs'/(name+item['extension'])
    assert sha(path.read_bytes())==item['binary']
    gui=stage/('neverd-gui' if linux else 'neverd-gui.app/Contents/MacOS/neverd-gui')
    if mode=='interaction':gui=stage/('neverd-jump' if linux else 'neverd-jump.app/Contents/MacOS/neverd-gui')
    worker=stage/'neverd-worker'
    assert gui.is_file() and worker.is_file()
    env=dict(os.environ,QT_QPA_PLATFORM='offscreen')
    env['LD_LIBRARY_PATH' if linux else 'DYLD_LIBRARY_PATH']=str(stage)+os.pathsep+env.get('LD_LIBRARY_PATH' if linux else 'DYLD_LIBRARY_PATH','')
    if trace:
        env.update(TRACED_WORKER=str(worker),TRACETO=str(out/(tag+'.log')))
        worker=root/'trace.py'
    with tempfile.TemporaryDirectory(dir=tmp) as d:
        f=Path(d)/path.name;os.link(path,f)
        report=Path(d)/'result.json'
        cmd=[str(gui),'--worker',str(worker),'--'+mode+'-benchmark',str(report),'--'+mode+'-benchmark-timeout',str(timeout*1000),'--fresh-layout',str(f)]
        startcpu=used()
        start=time.monotonic_ns()/1e6
        with sp.Popen(cmd,stdout=sp.PIPE,stderr=sp.STDOUT,env=env,start_new_session=True)as p:
            try:log=p.communicate(timeout=timeout+15)[0].decode(errors='replace')
            except sp.TimeoutExpired:
                os.killpg(p.pid,signal.SIGKILL)
                p.wait()
                raise
        end=time.monotonic_ns()/1e6
        cpu=used()-startcpu
        r=json.loads(report.read_bytes()) if report.exists() else {}
        if tag or p.returncode:
            key=tag or 'failure-'+name
            save(out/(key+'.json'),r)
            (out/(key+'.txt')).write_text(log[-5000:])
        assert p.returncode==0 and r['success'],(name,r.get('failure_reason'),r.get('error'),log[-600:])
        result=dict(cpu=cpu,wall=end-start)
        if mode=='startup':
            err=validate_report(r,p.returncode,f)
            assert not err,(name,err)
            m=r['milestones']
            if mode=='startup' and name not in first_rows:
                first_rows[name]=len(r['listing']['loaded_text'].split('\n'))
            result.update(m,entry_delay=r['clock_origin_monotonic_ms']-start,content=m['useful_frame_flushed_ms']-m['metadata_ms'],opened=m['metadata_ms']-m['worker_ready_ms'],identity=digest({**r['listing'],'loaded_text':r['listing']['loaded_text'].split('\n')[:first_rows[name]]}),full=digest(r['listing']),loaded=len(r['listing']['loaded_text'].split('\n')),current=r['listing']['current_address'],length=len(r['listing']['loaded_text']))
            result['launch']=result['entry_delay']+m['useful_frame_flushed_ms']
        else:
            result.update(count=r['function_count'],phases={})
            for k,v in r['phases'].items():
                samples=v['detail']
                assert samples and not v['missed'] and all(x.get('ready') and x.get('current') and len(x.get('listing',''))==64 and 'ms' in x for x in samples),(name,k,str([x for x in samples if not x.get('ready') or not x.get('current') or 'ms' not in x])[:550])
                result['phases'][k]=dict(median=v['p50_ms'],p95=v['p95_ms'],missed=v['missed'],times=[s.get('ms') for s in samples],identity=digest([{a:b for a,b in s.items()if a not in ('ms','painted_monotonic_ns')} for s in samples]))
        return result
if __name__=='__main__':
    mode,stage,*names=sys.argv[1:]
    for name in names:
        tag=mode+'-'+name+os.getenv('POST','')
        try:
            v=launch(stage,name,mode,tag,os.getenv('TRACE')=='1',int(os.getenv('TIMEOUT',180)))
            save(out/(tag+'-summary.json'),v)
            print(name,{k:round(x,2) if type(x)==float else x for k,x in v.items() if k not in ['identity','phases']},[(k,round(x['median'],2),round(x['p95'],2),x['missed'])for k,x in v.get('phases',{}).items()],flush=True)
        except Exception as e:print(name,'FAIL',str(e)[:460],flush=True)
