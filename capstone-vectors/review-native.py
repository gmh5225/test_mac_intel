from pathlib import Path
from statistics import median
import json,collections
r=Path(__file__).resolve().parent;d=lambda n:next(r.parent.glob(f'round{n}-*'));rd=lambda f:json.loads(f.read_bytes());put=lambda f,v:f.write_text(json.dumps(v,indent=2)+'\n')
run=rd(r/'native-run.json');q=rd(r/'tree.json');assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
def band(values):
 v=sorted(values);assert len(v)==17;return [median(v),v[3],v[-4]]
per={};hosts={};score={};reps={}
for p in sorted((r/'native').iterdir()):
 h=p.name;isa='aarch64'if '24.04-arm-'in h else 'x86_64'
 a=rd(p/'within-release-pairs.json');o=rd(p/'objects.json');images=rd(p/'paired-images.json');z=rd(p/'differential.json');cl=rd(p/'cleanup.json');done=rd(p/'complete.json')
 assert done['source']==q and done['complete']and isa in done['cpu']and cl['removed']and o['source']==q and len(a)==36
 assert list(map(lambda k:Path(k).name,o['changed']))==['X86Vex32Output.c.o'] and images['digests']=={'prior':o['before']['program'],'now':o['after']['program']}
 assert z['changed_mode'][0]==294912 and len(z['programs'])==6
 for k,row in a.items():
  ref='iced' if k.endswith('/0')else 'fast';checks=row['checks'];assert all(checks[t]==checks['prior'] for t in ('now','now-copy','prior-copy'))
  v=row['cycles']
  ratios={f'{x}/{y}':[band(b[y][i]/b[x][i] for b in v)for i in (0,1)]for x in ('now','now-copy','prior') for y in ('prior','prior-copy',ref) if x!=y}
  def direction(keys):
   vals=[v for k in keys for v in ratios[k]]
   return int(all(b[1]>1 for b in vals))-int(all(b[2]<1 for b in vals))
  effect=direction([x+'/'+y for x in ('now','now-copy')for y in ('prior','prior-copy')]);beat=direction([x+'/'+ref for x in ('now','now-copy')])
  per.setdefault(k,{})[h]=dict(isa=isa,effect=effect,rival=beat,ratio=ratios)
 hosts[h]=dict(isa=isa,cpu=done['cpu'],delta=o['changed'],record=z,body_count=len(o['after']['objects']),images=images,cleanup=cl)
assert collections.Counter(z['isa']for z in hosts.values())=={'aarch64':2,'x86_64':2}
for isa in ('aarch64','x86_64'):
 grid={k:[v for v in group.values()if v['isa']==isa]for k,group in per.items()}
 reps[isa]={key:[k for k,vs in grid.items()if all(v['effect']==sign for v in vs)]for key,sign in [('gains',1),('losses',-1)]}
 score[isa]={route:[sum(v['rival']==1 for k,vs in grid.items()if k.startswith(route+'/')and k.endswith('/'+str(mode))for v in vs)for mode in (0,1,2)]for route in ('private','capstone')}
out=dict(complete=True,performance_claim=False,overall_goal_complete=False,source=q,control=rd(r/"prior.json"),run=run,repeated=reps,vs_iced=score,hosts=hosts,cases=per)
for f in ('text-check-assessment','native-review','decision'):put(r/(f+'.json'),out)
print(reps,score)

