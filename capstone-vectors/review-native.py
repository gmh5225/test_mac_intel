from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');s=rd(p/'source.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};results={}
for h in sorted((p/'native').iterdir()):
    v=rd(h/'complete.json');c=rd(h/'cleanup.json');t=rd(h/'timings.json')
    assert v['complete'] and c['removed'] and v['source']==s and v['rows']==len(t)==12
    hosts[h.name]=dict(v,cleanup=c)
    for key,q in t.items():
        order,name=key.split('/')
        for mode,blocks in q['observations'].items():
            assert len(blocks)==19 and v['real_inputs'][name]['sampled']>0
            for ref,tag in [('native',x) for x in ('base','end','remaining','end_small','remaining_small')]+[('base',x) for x in ('end','remaining','end_small','remaining_small')]:
                band=[sorted((z[ref][col]/z[tag][col]-1)*100 for z in blocks.values()) for col in (0,1)]
                results.setdefault('/'.join((ref,tag,mode,name)),{})[h.name+'/'+order]=dict(percent=round(statistics.median(statistics.median(z) for z in band),3),direction=int(all(z[3]>0 for z in band))-int(all(z[-4]<0 for z in band)))
assert len(hosts)==2 and len({json.dumps(h['real_inputs'],sort_keys=True) for h in hosts.values()})==1
rep={k:[name for name,v in results.items() if len(v)==4 and all(t['direction']==sign for t in v.values())] for k,sign in [('gains',1),('losses',-1)]}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,isolated_register_access=True,run=run,source=s,hosts=hosts,comparisons=results,repeated=rep),indent=2)+'\n')
