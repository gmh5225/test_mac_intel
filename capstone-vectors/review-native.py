from collections import defaultdict
from itertools import product
from pathlib import Path
import json,statistics

p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json')
source=rd(p/'source.json')
assert run['conclusion']=='success'
assert run['head_sha']==(p/'native-revision.txt').read_text().strip()

def result(blocks,a,b):
    medians=[];signs=[]
    for x,y,clock in product(('','-copy'),('','-copy'),range(2)):
        ratios=sorted(100*(row[a+x][clock]/row[b+y][clock]-1) for row in blocks)
        assert len(ratios)==19
        medians.append(statistics.median(ratios))
        signs.append(1 if ratios[4]>0 else -1 if ratios[-5]<0 else 0)
    return dict(direction=signs[0] if len(set(signs))==1 else 0,percent=round(statistics.median(medians),3))

hosts={}
values=defaultdict(dict)
for host in sorted((p/'native').iterdir()):
    report=rd(host/'complete.json')
    assert report['complete'] and report['source']==source and rd(host/'cleanup.json')['removed']
    isa=report['isa']
    cpu=next(x['data'] for x in rd(host/'cpu.json')['lscpu'] if x['field']=='Model name:')
    view={tag:rd(host/('changed-archive-'+tag+'.json')) for tag in ('base','entry')}
    layout=rd(host/'layout-proof.json')
    a=rd(host/'opcode-access-base.json')
    for tag in ('entry',):
        assert a==rd(host/('opcode-access-'+tag+'.json')) and a['records']==122400
        assert rd(host/'records.json')[tag]==rd(host/'records.json')['base']
        if isa=='aarch64':
            assert not view[tag] and all(v['exact'] for v in layout[tag].values())
    hosts[host.name]=dict(isa=isa,cpu=cpu,layout=layout,changes=view)
    if isa!='x86_64':
        continue
    for domain,bench,suffix in (('public','public-timings',''),('target','held-out-timings','/capstone'),
                                ('private','held-out-timings','/private')):
        rows=rd(host/(bench+'.json'))
        for a,b in (('base','entry'),):
            key=domain+'/'+a+'-'+b
            values[key][host.name]={k:result(v['blocks'],a+suffix,b+suffix) for k,v in rows.items()}

assert len(hosts)==6 and sum(v['isa']=='x86_64' for v in hosts.values())==4
losses=defaultdict(dict)
for domain,vs in values.items():
    for cpu in sorted({x['cpu'] for x in hosts.values()}):
        shared=[v for h,v in vs.items() if hosts[h]['cpu']==cpu]
        if len(shared)>1:
            losses[domain][cpu]={k:[v[k]['percent'] for v in shared] for k in shared[0]
                                  if all(v[k]['direction']==-1 for v in shared)}
same_end=all(v['load_end'][0]==v['load_end'][1] for h in hosts.values() if h['isa']=='x86_64'
             for stage in h['layout'].values() for v in stage.values())
hot=all(not any(k in v['moved'] for k in ('.text','.rodata'))
        for h in hosts.values() if h['isa']=='x86_64' for stage in h['layout'].values() for v in stage.values())
q=dict(complete=True,run=run,source=source,hosts=hosts,results=values,repeat_losses=losses,same_load_end=same_end,hot=hot,
       qualified=hot and same_end and not any(z for k,v in losses.items() if k.endswith('/base-entry') for z in v.values()))
(p/'decision.json').write_text(json.dumps(q,indent=2)+'\n')
for d,rows in losses.items():
    print(d,{cpu:len(v) for cpu,v in rows.items()})


