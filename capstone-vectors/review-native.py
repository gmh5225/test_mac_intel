from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes())
r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
ref=rd(p/'windows-reference.json');hosts={};studies={};images=rd(p/'measured-base.json')
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');samples=rd(h/'window-samples.json');profile=rd(h/'profiles.json')
    assert q['complete'] and q['workloads']==len(profile)==36 and rd(h/'cleanup.json')['removed']
    assert q['program']==images['score'] and samples==ref['bins']
    hosts[h.name]=q
    for sample in samples:
        for mode in (1,2):
            for api in ('private','fast','capstone'):
                lo,hi=(profile[f'{sample}/{g}/{mode}/{api}'] for g in ('low','high'))
                assert lo['records']==hi['records'] and lo['records']>0
                n=lo['records'];events=hi['totals'].keys()
                assert all(sum(f[ev] for f in row['functions'].values())==row['totals'][ev] for row in (lo,hi) for ev in events)
                delta={f:round((hi['functions'].get(f,{}).get('Ir',0)-lo['functions'].get(f,{}).get('Ir',0))/n,3)
                       for f in hi['functions'].keys()|lo['functions'].keys()}
                ranking=sorted(delta.items(),key=lambda v:-v[1]);edges={}
                for g,row in (('low',lo),('high',hi)):
                    edges[g]={f:v for f,v in row['edges'].items() if f.endswith(' -> cs_decode_full_insn') and v}
                studies.setdefault(f'{sample}/{mode}/{api}',{})[h.name]=dict(n=n,
                    low={e:round(lo['totals'][e]/n,3) for e in events},high={e:round(hi['totals'][e]/n,3) for e in events},
                    additional_instructions=ranking[:14],fewer_instructions=ranking[-5:],full_edges=edges)
assert len(hosts)==2 and all(len(v)==2 for v in studies.values())
out=dict(complete=True,overall_goal_complete=False,run=r,source=rd(p/'source.json')['base'],hosts=hosts,samples=ref['bins'],comparisons=studies,
         interpretation='Per original instruction, exclusive guest events, obtained by subtracting one traversal epoch from two on the independently timed contiguous windows. Architectural instruction counts are distinct from wall-clock speed.')
(p/'decision.json').write_text(json.dumps(out,indent=2)+'\n')

