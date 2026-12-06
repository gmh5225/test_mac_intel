from itertools import product
from pathlib import Path
import json,statistics

p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
source=rd(p/'source.json')

def comparison(blocks,base,new):
    all_medians=[]; signs=[]
    for left,right,clock in product(('','-copy'),('','-copy'),range(2)):
        ratios=sorted(100*(row[base+left][clock]/row[new+right][clock]-1) for row in blocks)
        assert len(ratios)==25
        all_medians.append(statistics.median(ratios))
        signs.append(1 if ratios[5]>0 else -1 if ratios[-6]<0 else 0)
    return dict(median=round(statistics.median(all_medians),3),minimum=round(min(all_medians),3),
                maximum=round(max(all_medians),3),direction=signs[0] if len(set(signs))==1 else 0)

hosts={}
for node in sorted((p/'native').iterdir()):
    complete=rd(node/'complete.json')
    assert complete['complete'] and complete['source']==source and complete['isa']=='x86_64'
    assert rd(node/'cleanup.json')['removed']
    placement=rd(node/'placement.json');heap=rd(node/'heap.json')
    assert placement['base']['hot']==placement['padded']['hot']
    assert placement['padded']['end']==placement['entry']['end']
    cpu=next(x['data'] for x in rd(node/'cpu.json')['lscpu'] if x['field']=='Model name:')
    q=rd(node/'public-timings.json')
    assert len(q)==8
    hosts[node.name]=dict(cpu=cpu,heap=heap,
        matched_initial_heap=heap['entry'][0]==heap['padded'][0] and heap['padded'][0]-heap['base'][0]==16384,
        matched_allocations=heap['entry']==heap['padded'],
        placements={k:{x:v[x] for x in ('end','page_end','loads')} for k,v in placement.items()},
        timings={k:{a+'->'+b:comparison(v['blocks'],a,b) for a,b in (('base','entry'),('base','padded'),('padded','entry'))}
                 for k,v in q.items()})
assert len(hosts)==4
decision=dict(complete=True,run=run,source=source,hosts=hosts)
(p/'decision.json').write_text(json.dumps(decision,indent=2)+'\n')
for host in hosts.values():
    print(host['cpu'],host['matched_initial_heap'],host['matched_allocations'],host['timings']['arm64-ls/0'])

