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
 host=h.name;done=raw(r,host,'complete');caps=raw(r,host,'hardware-capability');timed=raw(r,host,'real-times');counter=raw(r,host,'hardware-events');linked=raw(r,host,'linked');cleanup=raw(r,host,'cleanup')
 assert done['source']==linked['source']==q and done['iced']==linked['iced']==m['iced_revision'] and done['neverd']==linked['neverd']==m['neverd']
 assert linked['drivers']==m['drivers'] and done['complete'] and len(timed)==18 and set(done['cases'])==set(timed) and len(counter)==4
 assert caps['restored'] and cleanup['removed'] and set(timed)=={p+'/'+str(i)for p in m['samples']for i in (0,1,2)}
 isa='aarch64' if 'ubuntu-24.04-arm-' in host else 'x86_64';assert isa in done['cpu']
 available=[k for k,v in caps['groups'].items()if v['supported']]
 hosts[host]=dict(isa=isa,cpu=done['cpu'],linked=linked,groups=available,capability=caps,cleanup=cleanup)
 pairs=raw(r,host,'within-release-pairs');images=raw(r,host,'paired-images');assert len(pairs)==36 and (images['digests']['prior']!=images['digests']['now'])==(isa=='x86_64') and images['digests']['now']==linked['program']
 def interval(z):
  z=sorted(z);assert len(z)==17;return [statistics.median(z),z[3],z[-4]]
 hosts[host]['release_pairs']={}
 for name,row in pairs.items():
  engine='iced' if name.endswith('/0')else'fast';cycles=row['cycles']
  ratio={a+'/'+b:[interval(t[b][i]/t[a][i]for t in cycles)for i in (0,1)]for a in ('now','now-copy','prior','prior-copy')for b in ('prior','prior-copy',engine)if a!=b}
  hosts[host]['release_pairs'][name]=ratio
 hosts[host]['release_pair_images']=images
 scope=raw(r,host,'scope');assert scope['candidate']==scope['broad' if isa=='x86_64' else 'shipping'] and scope['candidate']['program']==images['digests']['now'] and scope['shipping']['program']==images['digests']['prior'];hosts[host]['scope']=scope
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
 for key,values in counter.items():
  assert key.split('/')[0] in ('putty-32-0.85','libmvec-amd64') and key.endswith(('/1','/2'))
  assert (values['reps'],values['attempts'])==(timed[key]['reps'],timed[key]['attempts'])
  samples=values['events'];assert set(samples)==set(available)
  den=2*values['reps']*values['attempts'];stats={}
  for group,blocks in samples.items():
   baseline=caps['groups'][group]['active']
   assert len(blocks)==13 and all(set(b)=={'capstone','private','fast','fast+copy'} and all(set(z)==set(baseline) and min(z.values())>=0 for z in b.values())for b in blocks)
   per=cost(blocks,den)
   ratios={}
   for a in ('private','capstone'):
    for b in ('fast','fast+copy'):
     by_event={k:bounds13([s[a][k]/s[b][k]for s in blocks])for k in baseline if all(s[b][k]>0 for s in blocks)}
     if group=='work':
      for tag in (a,b):per[tag]['cycles_per_instruction']=bounds13([s[tag]['cycles:u']/s[tag]['instructions:u']for s in blocks])
      by_event['cycles_per_instruction']=bounds13([(s[a]['cycles:u']/s[a]['instructions:u'])/(s[b]['cycles:u']/s[b]['instructions:u'])for s in blocks])
     ratios[a+'/'+b]=by_event
   stats[group]=dict(per_attempt=per,paired_ratio=ratios)
  hardware.setdefault(key,{})[host]=stats
assert collections.Counter(z['isa']for z in hosts.values())=={'aarch64':2,'x86_64':2} and len(panels)==60 and len(groups)==10
for k,items in groups.items():
 assert len(items)==24;scores[k]=dict(wins=sum(x[0]for x in items),total=len(items),all_copy_pairs_wins=sum(x[1]for x in items))
summary={}
for k,vs in panels.items():
 assert set(vs)==set(hosts);s=dict(cpu_min=min(v['cpu'][0] for v in vs.values()),cpu_max=max(v['cpu'][0]for v in vs.values()),wins=sum(v['win']for v in vs.values()),n=len(vs))
 for field in ('capstone_ns','iced_ns'):
  s[field]=[min(v[field]for v in vs.values()),max(v[field]for v in vs.values())]
 summary[k]=s
src={'base':q};save(r/'source.json',src);save(r/'by-program-base.json',dict(complete=True,run=run,source=src,stage='base',summary=summary,programs=panels))
proof=dict(complete=True,run=run,source=src,hosts=hosts,control=controls,iced={'base':scores},baseline_only=True)
save(r/'release-assessment.json',proof);save(r/'hardware-costs.json',dict(complete=True,run=run,source=src,rows=hardware,units='per attempted instruction, except cycles_per_instruction and paired ratios'))
save(r/'native-review.json',proof);save(r/'decision.json',proof)
print(scores)

