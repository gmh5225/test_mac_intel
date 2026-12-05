from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};cm={}
def compare(blocks,a,b):
    med=[];directions=[]
    for suffix in ('','-copy'):
        for other in ('','-copy'):
            for i in (0,1):
                vals=sorted(100*(z[a+suffix][i]/z[b+other][i]-1) for z in blocks);assert len(vals)==15
                med.append(statistics.median(vals));directions.append(1 if vals[3]>0 else -1 if vals[-4]<0 else 0)
    return {'percent':round(statistics.median(med),3),'direction':directions[0] if len(set(directions))==1 else 0}
for h in (p/'native').iterdir():
    j=rd(h/'complete.json');clean=rd(h/'cleanup.json');times=rd(h/'timings.json')
    assert j['complete'] and j['source']==s and clean['removed'] and j['rows']==len(times)==18;j['cleanup']=clean;hosts[h.name]=j
    checks=rd(h/'intel-equivalence.json');assert len(checks)==7 and rd(h/'abi-hooks.json')['cases']==396
    j['semantic_comparisons']=checks
    options=[rd(h/('transitions-'+tag+'.json')) for tag in s]
    assert all(q==options[0] and [row[3] for row in q]==[25200,25200] for q in options)
    j['option_transitions']=options[0]
    pairs=[(ref,tag+'/'+engine) for ref in ('iced','fast') for tag in s for engine in ('capstone','private')]+[(t+'/'+eng,'records/'+eng) for t in ('base','entry') for eng in ('capstone','private')]
    for key,info in times.items():
        assert len({tuple(row[2:5]) for row in info['inputs'].values()})==1
        for a,b in pairs:
            if a in info['blocks'][0]:cm.setdefault(a+' -> '+b,{}).setdefault(key,{})[h.name]=compare(info['blocks'],a,b)
assert len(hosts)==4 and len({json.dumps(v['inputs'],sort_keys=True) for v in hosts.values()})==1
per={}
for isa in ('x86_64','aarch64'):
    select=[k for k,q in hosts.items() if q['isa']==isa];assert len(select)==2
    for pair,rows in cm.items():
        per.setdefault(isa,{})[pair]={k:sum(all(v[h]['direction']==i for h in select) for v in rows.values()) for k,i in [('faster',1),('slower',-1)]};per[isa][pair]['total']=len(rows)
foreign={}
for h in (p/'native').iterdir():
    times=rd(h/'public-timings.json');assert len(times)==39 and len(rd(h/'public-records.json'))==9
    assert rd(h/'riscv-domain.json')['records']==[11352864,2812704,6405120]
    hosts[h.name]['changed_objects']={t:rd(h/('changed-'+t+'.json')) for t in s}
    for key,row in times.items():
        for left in ('base','entry'):
            med=[];dirs=[]
            for a in ('','-copy'):
                for b in ('','-copy'):
                    for i in (0,1):
                        values=sorted(100*(v[left+a][i]/v['records'+b][i]-1) for v in row['blocks']);assert len(values)==19
                        med.append(statistics.median(values));dirs.append(1 if values[4]>0 else -1 if values[-5]<0 else 0)
            foreign.setdefault(left+' -> records',{}).setdefault(key,{})[h.name]=dict(percent=round(statistics.median(med),3),direction=dirs[0] if len(set(dirs))==1 else 0)
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,comparisons=cm,per_isa=per,public_controls=foreign),indent=2)+'\n')
