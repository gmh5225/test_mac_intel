from pathlib import Path
import collections,json,statistics
r=Path(__file__).resolve().parent;d=lambda n:next(r.parent.glob(f'round{n}-*'))
exec((d(3746)/'nov28-operand-results.py').read_text().split('r=d(4430)')[0])
run=rd(r/'native-run.json');m=rd(r/'experiment.json');q=rd(r/'tree.json')
assert run['head_sha']==(r/'native-revision.txt').read_text().strip() and run['conclusion']=='success'
hosts={};panels={};groups=collections.defaultdict(list);hardware={};controls={};scores={}
def bounds13(xs):
 assert len(xs)==13
 v=sorted(xs);return [statistics.median(v),v[2],v[-3]]
def labels(tag,checks):return [tag]+([tag+'+copy'] if tag+'+copy' in checks else [])
def win(v):return all(pair[1]>1 for pair in v.values())
def cost(c,den):
 return {t:{k:bounds13([v[t][k]/den for v in c])for k in c[0][t]}for t in c[0]}
for h in sorted((r/'native').iterdir()):
 host=h.name;done=raw(r,host,'complete');timed=raw(r,host,'real-times');linked=raw(r,host,'linked');cleanup=raw(r,host,'cleanup')
 assert done['source']==linked['source']==q and done['iced']==linked['iced']==m['iced_revision'] and done['neverd']==linked['neverd']==m['neverd']
 assert linked['drivers']==m['drivers'] and done['complete'] and cleanup['removed'] and len(timed)==12 and set(done['cases'])==set(timed)
 isa=done['machine'];system=done['system'];key=system+'/'+isa
 hosts[host]=dict(isa=isa,system=system,cpu=done['cpu'],group=key,linked=linked,cleanup=cleanup,routes=raw(r,host,'routes'))
 extents=raw(r,host,'zlib-extents');assert raw(r,host,'frozen-subjects')==m['provenance'] and set(extents)==set(m['samples'])
 assert all(z['record_check']['code']==0 and z['bytes']+sum(b-a for a,b in z['omitted'])==m['provenance'][k]['size'] for k,z in extents.items())
 hosts[host]['extents']=extents
 for k,v in timed.items():
  program,mode=k.split('/');blocks=v['blocks'];checks=v['checks'];denom=2*v['reps']*v['attempts']
  assert len(blocks)==17 and denom>0 and all(z[:3]==checks['private'][:3]and sum(z[:2])*2==denom for z in checks.values())
  assert all(set(b)==set(checks)and all(set(s)=={'cpu','wall'} and min(s.values())>0 for s in b.values())for b in blocks)
  assert all(checks[t]==checks[t.partition('+')[0]]for t in checks if '+'in t)
  for rival in ('iced','fast'):
   if rival not in checks:continue
   for route in ('private','capstone'):
    pairs={t+'/'+o:{clock:bounds([b[o][clock]/b[t][clock]for b in blocks]) for clock in ('cpu','wall')}for t in labels(route,checks)for o in labels(rival,checks)}
    primary=pairs[route+'/'+rival];passed=win(primary);explicit=all(win(row)for row in pairs.values())
    key='/'.join((route,program,mode,rival))
    panels.setdefault(key,{})[host]=dict(**primary,win=passed,all_copy_pairs_win=explicit,pairs=pairs,capstone_ns=statistics.median(b[route]['cpu']for b in blocks)/denom,iced_ns=statistics.median(b[rival]['cpu']for b in blocks)/denom)
    groups['/'.join((route,mode,rival))].append((passed,explicit))
  comparisons={}
  for t in checks:
   if '+'not in t:continue
   ref=t.partition('+')[0];comparisons[t]={clock:bounds([b[ref][clock]/b[t][clock]for b in blocks])for clock in ('cpu','wall')}
  controls.setdefault(k,{})[host]=comparisons
assert collections.Counter(z['group'] for z in hosts.values())=={'Darwin/arm64':2,'Darwin/x86_64':2,'Linux/x86_64':2,'Linux/aarch64':2} and len(panels)==40 and len(groups)==10
for k,items in groups.items():
 assert len(items)==32;scores[k]=dict(wins=sum(x[0]for x in items),total=len(items),all_copy_pairs_wins=sum(x[1]for x in items))
summary={}
for k,vs in panels.items():
 assert set(vs)==set(hosts);s=dict(cpu_min=min(v['cpu'][0] for v in vs.values()),cpu_max=max(v['cpu'][0]for v in vs.values()),wins=sum(v['win']for v in vs.values()),n=len(vs))
 for field in ('capstone_ns','iced_ns'):
  s[field]=[min(v[field]for v in vs.values()),max(v[field]for v in vs.values())]
 summary[k]=s
src={'base':q};save(r/'source.json',src);save(r/'by-program-zlib.json',dict(complete=True,run=run,source=src,stage='base',summary=summary,programs=panels))
by_system={}
for group in sorted(set(v['group']for v in hosts.values())):
 names={h for h,v in hosts.items() if v['group']==group}
 assert len(names)==2
 selected={}
 for key in groups:
  route,mode,other=key.split('/')
  rows={s.split('/')[1]:[v[h]for h in sorted(names)]for s,v in panels.items()if s.split('/')[0]==route and s.endswith('/'+mode+'/'+other)}
  assert len(rows)==4
  selected[key]=dict(wins=sum(z['all_copy_pairs_win']for rs in rows.values()for z in rs),total=8,repeated=[p for p,rs in rows.items()if all(z['all_copy_pairs_win']for z in rs)],ratios={p:[z['cpu'][0]for z in rs]for p,rs in rows.items()})
 by_system[group]=selected
proof=dict(complete=True,run=run,source=src,hosts=hosts,control=controls,iced={'base':scores},by_system=by_system,baseline_only=True)
for f in ('host-zlib-assessment','native-review','decision'):save(r/(f+'.json'),proof)
print({k:{n:v['wins']for n,v in z.items()}for k,z in by_system.items()})
