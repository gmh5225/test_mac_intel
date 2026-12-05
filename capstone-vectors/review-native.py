from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
def compare(b,a,c):
    vals=[];sg=[]
    for old in ('','-copy'):
        for new in ('','-copy'):
            for i in (0,1):
                v=sorted(100*(x[a+old][i]/x[c+new][i]-1) for x in b);assert len(v)==15
                vals.append(statistics.median(v));sg.append(1 if v[3]>0 else -1 if v[-4]<0 else 0)
    return dict(percent=round(statistics.median(vals),3),direction=sg[0] if len(set(sg))==1 else 0)
hosts={};paired={}
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'] and q['transitions']['records']>0
    tm=rd(h/'timings.json');assert len(tm)==q['workloads']==15;hs=rd(h/'counts.json');views=rd(h/'real-cache-views.json');assert len(views)==30;hosts[h.name]=dict(q,counts=hs,real_cache_views=views,cleanup=rd(h/'cleanup.json'))
    hosts[h.name]['scan_code']={t:rd(h/('scan-code-'+t+'.json')) for t in s}
    hosts[h.name]['callbacks']={t:rd(h/('callbacks-'+t+'.json')) for t in ('entry','records')}
    assert len(set(json.dumps(t,sort_keys=True) for t in hosts[h.name]['callbacks'].values()))==1
    hosts[h.name]['dispatch_objects']=rd(h/'dispatch-objects.json')
    hosts[h.name]['vector_guard_cases']=rd(h/'vector-guard.json');assert hosts[h.name]['vector_guard_cases']==1572864
    hosts[h.name]['scan_code']={t:rd(h/('scan-code-'+t+'.json')) for t in s}
    hosts[h.name]['callbacks']={t:rd(h/('callbacks-'+t+'.json')) for t in ('entry','records')}
    assert len(set(json.dumps(t,sort_keys=True) for t in hosts[h.name]['callbacks'].values()))==1
    hosts[h.name]['dispatch_objects']=rd(h/'dispatch-objects.json')
    hosts[h.name]['scan_code']={t:rd(h/('scan-code-'+t+'.json')) for t in s}
    hosts[h.name]['callbacks']={t:rd(h/('callbacks-'+t+'.json')) for t in ('entry','records')}
    assert len(set(json.dumps(t,sort_keys=True) for t in hosts[h.name]['callbacks'].values()))==1
    hosts[h.name]['dispatch_objects']=rd(h/'dispatch-objects.json')
    hosts[h.name]['scan_domain']=rd(h/'scan-guards.json');assert hosts[h.name]['scan_domain']['cases']==33030144
    hosts[h.name]['batch_loops']={t:rd(h/('native-loops-'+t+'.json')) for t in s}
    hosts[h.name]['number_stream']=rd(h/'number-stream.json');hosts[h.name]['number_callbacks']=rd(h/'number-callbacks.json')
    hosts[h.name]['packed_coverage']={tag:rd(h/('packed-coverage-'+tag+'.json')) for tag in ('entry','records')}
    for k,z in tm.items():
        pairs=[('base/capstone','entry/capstone'),('base/private','entry/private'),('base/capstone','records/capstone'),('entry/capstone','records/capstone'),('entry/private','records/private'),('records/iced','records/capstone')]
        if not k.endswith('/0'):pairs.append(('records/fast','records/capstone'))
        for a,b in pairs:paired.setdefault(a+'->'+b,{}).setdefault(k,{})[h.name]=compare(z['blocks'],a,b)
    att=rd(h/'att-timings.json');assert len(att)==8
    for k,row in att.items():
        for engine in ('private','capstone'):
            for a,b in [('base','entry'),('entry','records'),('base','records')]:
                x,y=[t+'/'+engine for t in (a,b)]
                paired.setdefault('att/'+x+'->'+y,{}).setdefault(k,{})[h.name]=compare(row['blocks'],x,y)
assert len(hosts)==2 and len({json.dumps(z['counts'],sort_keys=True) for z in hosts.values()})==1
repeated={phase:{j:[k for k,rows in tabs.items() if all(t['direction']==v for t in rows.values())] for j,v in [('gains',1),('losses',-1)]} for phase,tabs in paired.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,timed_stages=['base','entry','records'],hosts=hosts,comparisons=paired,repeated=repeated),indent=2)+'\n')
