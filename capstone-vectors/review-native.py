from pathlib import Path
import json,statistics,collections
r=Path(__file__).resolve().parent;rd=lambda p:json.loads(p.read_bytes());run=rd(r/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
stages=['stock','control','inline','view'];hosts={};cells={}
for h in (r/'native').iterdir():
 z=rd(h/'complete.json');cl=rd(h/'cleanup.json');assert z['source']==rd(r/'view.json')and z['complete']and cl['removed']
 im=rd(h/'images.json');guards=rd(h/'guards.json');records=rd(h/'record-counts.json');cases=rd(h/'timings.json');inputs=rd(h/'programs.json')
 assert len(inputs)==8 and len(records)==48 and len(cases)==24 and all(x==299520 for x in guards['aarch64'].values())
 assert all(im['mixed'][s]==im['mixed']['stock']for s in stages) and [Path(k).name for k,v in im['aarch64']['control']['objects'].items()if v!=im['aarch64']['view']['objects'][k]]==['SStream.c.o']
 hosts[h.name]=dict(isa=z['host'],cleanup=cl,images=im,states=guards,records=records,inputs=inputs)
 for k,v in cases.items():
  rows=v['cycles'];assert len(rows)==17
  for a,b in [('view','stock'),('control','stock'),('inline','stock'),('view','control'),('view','inline')]:
   pairs={}
   for aa in (a,a+'+copy'):
    for bb in (b,b+'+copy'):
     obs=[sorted(t[bb][i]/t[aa][i]for t in rows)for i in (0,1)];pairs[aa+'/'+bb]=[[statistics.median(z),z[3],z[-4]]for z in obs]
   allv=[e for o in pairs.values()for e in o];effect=int(all(e[1]>1 for e in allv))-int(all(e[2]<1 for e in allv))
   cells.setdefault(a+'/'+b,{}).setdefault(k,{})[h.name]=dict(direction=effect,pairs=pairs)
assert collections.Counter(v['isa']for v in hosts.values())=={'x86_64':2,'aarch64':2}
repeat={}
for contrast,cases in cells.items():
 for isa in ('x86_64','aarch64'):
  hs=[h for h,v in hosts.items()if v['isa']==isa]
  repeat.setdefault(contrast,{})[isa]={m:[k for k,z in cases.items()if all(z[h]['direction']==n for h in hs)]for m,n in [('gains',1),('losses',-1)]}
out=dict(complete=True,overall_goal_complete=False,run=run,source={s:rd(r/(s+'.json'))for s in stages},hosts=hosts,cells=cells,repeated=repeat)
for f in ('decision','native-review','split-owner-assessment'):(r/(f+'.json')).write_text(json.dumps(out,indent=2)+'\n')
print({k:{a:{d:len(p)for d,p in z.items()}for a,z in v.items()}for k,v in repeat.items()})

