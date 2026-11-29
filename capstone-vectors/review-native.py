from pathlib import Path
import collections,json,statistics
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());q=rd(r/'split-candidate.json');run=rd(r/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hw={};comparisons={}
for h in (r/'native').iterdir():
 z=rd(h/'complete.json');cl=rd(h/'cleanup.json');timings=rd(h/'timings.json');arch=z['host'];raw=rd(h/'record-counts.json');programs=rd(h/'programs.json');imgs=rd(h/'images.json')
 assert z['source']==q and z['complete']and cl['removed']and len(timings)==36 and len(raw)==24 and imgs['mixed']['stock']==imgs['mixed']['view']
 equivalence={}
 for a,stages in imgs.items():
  expect='reference' if (a=='ppc64el' or (a=='riscv64' and arch=='aarch64'))else 'stock'
  assert stages['view']==stages[expect]
  equivalence[a]=dict(same_as=expect,objects=len(stages['view']['objects']),archive=stages['view']['archive'],exe=stages['view']['exe'])
 hw[h.name]=dict(equivalence=equivalence,isa=arch,cleanup=cl,guards=rd(h/'guards.json'),records=raw,inputs=programs,identical_mixed=imgs['mixed']['view']['exe'])
 for k,v in timings.items():
  rows=v['cycles'];assert len(rows)==17
  pairs={}
  for a,b in [(a,b)for a in ('view','view+copy')for b in ('stock','stock+copy')]+[('view+copy','view'),('stock+copy','stock')]:
   stats=[]
   for col in (0,1):
    obs=sorted(x[b][col]/x[a][col]for x in rows);stats.append([statistics.median(obs),obs[3],obs[-4]])
   pairs[a+'/'+b]=stats
  def dir(keys):
   data=[i for n in keys for i in pairs[n]];return int(all(v[1]>1 for v in data))-int(all(v[2]<1 for v in data))
  comparisons.setdefault(k,{})[h.name]=dict(pairs=pairs,effect=dir(list(pairs)[:4]),stock_control=dir(['stock+copy/stock']),candidate_control=dir(['view+copy/view']))
assert collections.Counter(h['isa']for h in hw.values())=={'x86_64':2,'aarch64':2}
first=next(iter(hw.values()));assert all(h['inputs']==first['inputs']and h['records']==first['records']for h in hw.values())
rep={}
for isa in ('x86_64','aarch64'):
 cohort=[h for h,v in hw.items()if v['isa']==isa];rep[isa]={field:{key:[k for k,z in comparisons.items()if all(z[h][field]==sign for h in cohort)]for key,sign in [('gains',1),('losses',-1)]}for field in ('effect','stock_control','candidate_control')}
out=dict(complete=True,source=q,run=run,hosts=hw,comparisons=comparisons,repeated=rep)
for name in ('dedicated-text-results','native-review','decision'):(r/(name+'.json')).write_text(json.dumps(out,indent=2)+'\n')
print(rep)

