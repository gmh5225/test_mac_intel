import hashlib,json,math,os,random,subprocess as sp
from pathlib import Path
def run_programs(r,w,cases,foreign,save):
 def measure(name,cmd,visits):
  tags={t+s:t for t in ('base','lane','word')for s in ('','+copy')}
  trace={}
  def run(t,n):
   tag=tags[t];args=cmd('base' if tag=='base' else 'word',n)
   env=dict(os.environ,CAPSTONE_MEASURE_ROUTE='1' if tag=='word' else '0')
   if t not in trace:
    v=sp.run(['setarch',os.uname().machine,'-R',*args],text=True,capture_output=True,env=dict(env,CAPSTONE_MEASURE_TRACE='1'),check=True)
    obs=[list(map(int,z.split()))for z in v.stderr.splitlines()];assert len(obs)==1
    trace[t]=dict(exe=Path(args[0]).name,inode=Path(args[0]).stat().st_ino,state=obs[0]);return list(map(int,v.stdout.split()))
   return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',*args],text=True,env=env).split()))
  warm={t:run(t,1)for t in tags};assert all(x[2:-1]==warm['base'][2:-1]for x in warm.values())
  n=max(1,math.ceil(15e6/min(v[0]for v in warm.values())));checks={t:run(t,n)[2:]for t in tags}
  assert all(v==checks['base'] for v in checks.values())
  rng=random.Random('segments/'+name);order=list(tags);blocks=[]
  for _ in range(visits):
   rng.shuffle(order);b={}
   for t in order+order[::-1]:
    v=run(t,n);assert v[2:]==checks[t];row=b.setdefault(t,[0,0]);row[0]+=v[0];row[1]+=v[1]
   blocks.append(b)
  return dict(n=n,checks=checks,blocks=blocks,trace=trace)
 timing={};records={}
 for key,case in cases.items():
  mode,blob,ext,bits=case;name=key.split('/')[0]
  for route in ('private','capstone'):
   args=lambda t,n:[w/('x86-'+t),route,str(mode),str(n),blob,ext,str(bits)]
   freq=35 if name in ('libmvec-amd64','putty-32-0.85','jpeg-avx2-i386')else 17
   row=measure(route+'/'+key,args,freq)
   timing[route+'/'+key]=row;save('timings',timing)
 for f in foreign:
  for mode in (0,1,2):
   name='foreign/'+f['name']+'/'+str(mode);args=lambda t,n:[w/('foreign-'+t),f['arch'],w/(f['name']+'.text'),str(mode),str(n)]
   row=measure(name,args,17);assert all(v==row['checks']['base'] for v in row['checks'].values());timing[name]=row;save('timings',timing)
 assert len(timing)==51

