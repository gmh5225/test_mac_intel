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
controls=defaultdict(dict)
results={}
expected=rd(p/'expected-images.json')
def result(blocks,a,b):
    medians=[]
    signs=[]
    for left,right,clock in product(('','-copy'),('','-copy'),range(2)):
        r=sorted(100*(row[a+left][clock]/row[b+right][clock]-1) for row in blocks)
        assert len(r) in (11,19)
        medians.append(statistics.median(r))
        edge=len(r)//4
        signs.append(1 if r[edge]>0 else -1 if r[-edge-1]<0 else 0)
    return dict(direction=signs[0] if len(set(signs))==1 else 0,percent=round(statistics.median(medians),3))

for host in sorted((p/'native').iterdir()):
    summary=rd(host/'complete.json')
    assert summary['complete'] and summary['source']==source and rd(host/'cleanup.json')['removed']
    assert rd(host/'standalone-engines.json')['separate']
    assert rd(host/'dispatch-target.json')['record']
    isa=summary['isa']
    ar=rd(host/'archive-base.json')
    entry=rd(host/'archive-entry.json')
    assert ar['objects'].keys()==entry['objects'].keys()
    changed={k for k,v in ar['objects'].items() if v!=entry['objects'][k]}
    assert ({'X86DisassemblerDecoder.c.o','cs.c.o'} <= changed <= {'X86Vex32Output.c.o','X86DisassemblerDecoder.c.o','cs.c.o'}) if isa=='x86_64' else not changed
    assert rd(host/'opcode-access-base.json')==rd(host/'opcode-access-entry.json')
    assert rd(host/'opcode-access-entry.json')['records']==122400
    for name in ('records','boundaries'):
        v=rd(host/(name+'.json'))
        assert v['base']==v['entry']
    callbacks=rd(host/'callbacks.json')
    assert callbacks['entry']==callbacks['base'] and callbacks['entry']['callbacks']==542
    gd=rd(host/'guard-domain.json')
    assert gd['entry'][0]>gd['entry'][1]>0
    layout=rd(host/'layout-proof.json')
    if isa=='aarch64':
        assert all(v['exact'] for v in layout.values())
    else:
        assert all('unrecognized' in v for v in layout.values())
        assert rd(host/'scalar-equivalence.json')['count']==122880
        assert rd(host/'memory-oracle.json')['canonical']
    cpu=next(v['data'] for v in rd(host/'cpu.json')['lscpu'] if v['field']=='Model name:')
    times=rd(host/'held-out-timings.json')
    public=rd(host/'public-timings.json')
    assert len(times)==25 and len(public)==39
    controls['public-samples'][host.name]={k:result(v['blocks'],'base','entry') for k,v in public.items()}
    for route in ('capstone','private'):
        controls[route][host.name]={k:result(v['blocks'],'base/'+route,'entry/'+route) for k,v in times.items()}
    comparison={}
    for k,v in times.items():
        if k.startswith('libjpeg-pe32-') and k.endswith('/att/2'):
            n=v['repetitions']
            comparison[k]={engine:round(statistics.median(row[engine+suffix][1]/(2*n*v['inputs'][engine][2])
                for row in v['blocks'] for suffix in ('','-copy')),3)
                for engine in ('base/capstone','entry/capstone','iced')}
    results[host.name]=dict(isa=isa,cpu=cpu,layout=layout,cleanup=rd(host/'cleanup.json'),comparison=comparison)
assert sum(v['isa']=='x86_64' for v in results.values())==2
losses={}
for domain,vs in controls.items():
    keys=list(next(iter(vs.values())))
    losses[domain]={}
    for cpu in sorted(set(v['cpu'] for v in results.values())):
        hs=[k for k,h in results.items() if h['cpu']==cpu and h['isa']=='x86_64']
        if len(hs)>1:
            losses[domain][cpu]={k:{h:vs[h][k]['percent'] for h in hs} for k in keys
                                 if all(vs[h][k]['direction']==-1 for h in hs)}
hot=all(v['hot_sections_identical_without_access_calls'] for h in results.values() if h['isa']=='x86_64' for v in h['layout'].values())
same_riscv=all(v['placement']['before']['riscv_address']==v['placement']['after']['riscv_address'] and
    v['placement']['after']['riscv_offset']==0x780
    for h in results.values() if h['isa']=='x86_64' for v in h['layout'].values())
same_load_end=all(v['same_load_end'] for h in results.values() if h['isa']=='x86_64' for v in h['layout'].values())
qualified=same_riscv and not any(rows for by_cpu in losses.values() for rows in by_cpu.values()) and all(
    controls['capstone'][host][k]['direction']==1
    for host,node in results.items() if node['isa']=='x86_64' for k in ('libjpeg-pe32-sse2/att/2','libjpeg-pe32-avx2/att/2'))
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=source,hosts=results,hot=hot,
    repeat_losses=losses,timings=controls,qualified=False,diagnostic=True,same_load_end=same_load_end,same_riscv=same_riscv),indent=2)+'\n')
print(json.dumps(dict(hot=hot,same_load_end=same_load_end,qualified=False,diagnostic=True,losses=losses),indent=2))

