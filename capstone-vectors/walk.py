from pathlib import Path
import collections,hashlib,json,os,subprocess as sp
from windows import cut_ranges,rows,write_spans
def profile(dump):
    lines=dump.read_text(errors='replace').splitlines()
    events=next(l.split()[1:] for l in lines if l.startswith('events:'))
    positions=len(next(l.split()[1:]for l in lines if l.startswith('positions:')))
    def vec():return [0]*len(events)
    exclusive=collections.defaultdict(vec);incoming=collections.defaultdict(vec)
    calls=collections.Counter();pending=None;owner=None;callee=None
    for line in lines:
        if line.startswith('fn='):owner=line[3:]
        elif line.startswith('cfn='):callee=line[4:]
        elif line.startswith('calls='):
            assert callee is not None
            pending=callee;calls[callee]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):pending=False
        elif line and line[0].isdigit():
            values=list(map(int,line.split()[positions:]))
            if pending is not False and owner:
                dest=exclusive[owner] if pending is None else incoming[pending]
                for i,v in enumerate(values):dest[i]+=v
            pending=None
    totals=list(map(int,next(l[8:]for l in lines if l.startswith('summary:')).split()))
    totals += [0]*(len(events)-len(totals))
    exclusive_total=[sum(z[i]for z in exclusive.values())for i in range(len(events))]
    assert exclusive and len(totals)==len(events) and {'Ir','Dr','Dw','Bc','Bi'}<=set(events) and totals[0]>0
    # In-flight requests at the very end of an epoch can cause a short difference.
    assert abs(exclusive_total[0]-totals[0])<max(100,totals[0]/1000),(exclusive_total,totals)
    return dict(events=events,totals=totals,exclusive_totals=exclusive_total,exclusive=dict(exclusive),incoming=dict(incoming),calls=calls)
def visit(r,w,cases,save):
    def get(*args):return sp.check_output(args,text=True)
    exe=w/'runner';raw=w/'profile.epoch'
    fixed=hashlib.sha256(exe.read_bytes()).hexdigest()
    results={}
    for case,(mode,data,spans,bits) in cases.items():
        name=case.split('/')[0]
        if mode not in (1,2) or name not in ('libmvec-amd64','putty-32-0.85','libssl3t64-amd64'):continue
        orig=[tuple(map(int,z.split()))for z in spans.read_text().splitlines()]
        a,b=w/'orig.labels',w/'cut.labels';get(w/'label',bits,str(mode),data,spans,a)
        cuts=cut_ranges(orig,rows(a));cutfile=w/'all.tsv';write_spans(cutfile,cuts);get(w/'label',bits,str(mode),data,cutfile,b)
        before,after=iter(rows(a)),iter(rows(b))
        groups={'specialized':[],'high-generic':[]}
        for span in cuts:
            ct=collections.Counter()
            for _ in range(span[3]):
                x,y=next(before),next(after);assert x[:3]==y[:3];ct[y[3]]+=1
            if span[3]!=64 or ct['I']:continue
            if ct['G']>=5:groups['high-generic'].append((span,ct))
            elif not ct['G'] and ct['S']:groups['specialized'].append((span,ct))
        assert next(before,None)is None and next(after,None)is None
        count=min(32,*map(len,groups.values()));assert count>=8,(case,count)
        for group,all_spans in groups.items():
            items=[all_spans[(2*i+1)*len(all_spans)//(2*count)]for i in range(count)]
            stages=sum((ct for _,ct in items),collections.Counter());path=w/'sample.tsv';write_spans(path,[span for span,_ in items])
            span_sha=hashlib.sha256(path.read_bytes()).hexdigest()
            checks=[]
            for engine in ('private','fast'):
                args=[exe,engine,str(mode),'1',data,path,bits];direct=list(map(int,get(*args).split()))[2:]
                traced=list(map(int,get('valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(raw),'--log-file='+str(w/'vg.log'),*args).split()))[2:]
                assert direct==traced and direct[0]==64*count and direct[1]==0,(case,group,engine,direct,traced)
                checks.append(direct[:3])
                dumps=list(w.glob(raw.name+'*'));epoch,=[f for f in dumps if 'Client Request: measure' in f.read_text(errors='replace')]
                values=profile(epoch)
                results[case+'/'+group+'/'+engine]=dict(stages=stages,span_sha=span_sha,rows=64*count,checks=direct,profile=values)
                for f in dumps:f.unlink()
            assert checks[0]==checks[1]
        save('window-symbol-counts',results)
    assert len(results)==24 and hashlib.sha256(exe.read_bytes()).hexdigest()==fixed

