"""Attribute the remaining real IFMA formatting work to runtime functions on identical address ranges."""
from pathlib import Path
import hashlib,json,subprocess as sp
from counter import profile
def inspect(r,w,cases,save):
    def call(*args):return sp.check_output(args,text=True)
    _,data,intervals,bits=cases['openssl-ifma/1'];sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    subset=w/'ifma-memory.tsv'
    counts=list(map(int,call(w/'classify',data,intervals,subset).split()))
    assert counts[0]==3277 and counts[1]>0 and counts[1]+counts[2]==616,counts
    result={};tiers=('families','scoped','memory')
    for label,path,expected in [('complete',intervals,counts[0]),('memory',subset,counts[1])]:
        for mode in (1,2):
            answers={};bounds=None
            for stage,engine in [(t,'capstone') for t in tiers]+[('scoped','private'),('scoped','fast')]:
                exe=w/('score-'+stage);args=[exe,engine,str(mode),'1',data,path,bits]
                direct=list(map(int,call(*args).split()))[2:];assert direct[0]==expected,(label,engine,direct)
                if bounds is None:bounds=direct[:3]
                assert direct[:3]==bounds
                trace=w/'epoch'
                actual=list(map(int,call('valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(trace),'--log-file='+str(w/'vg.log'),*args).split()))[2:]
                assert actual==direct;dumps=list(w.glob('epoch*'));epoch,=[f for f in dumps if 'Client Request: measure' in f.read_text(errors='replace')]
                p=profile(epoch);results=dict(zip(p['events'],p['totals']))
                answers[stage+'/'+engine]=dict(state=direct,image=sha(exe),totals=results,exclusive={key:z[0] for key,z in p['exclusive'].items()},calls=p['calls'])
                for f in dumps:f.unlink()
            assert len({tuple(answers[t+'/capstone']['state']) for t in tiers})==1
            result[label+'/'+str(mode)]=dict(records=expected,intervals=sha(path),rowCount=len(path.read_text().splitlines()),engines=answers)
            save('work',result)
    save('complete',dict(complete=True,source=json.loads((r/'source.json').read_bytes()),counts=counts,programs=len(result),version=call('valgrind','--version').strip(),cpu=call('lscpu')))
