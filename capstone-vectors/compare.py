import hashlib,json,math,os,random,subprocess as sp
from pathlib import Path
def run_programs(r,w,cases,foreign,save):
 from images import Image
 images={family:Image(w,family)for family in ('x86','foreign')}
 def measure(name,cmd,visits):
  tags={'base':'base','base+copy':'base','fixed':'fixed','fixed+copy':'fixed','matched':'matched','matched+copy':'matched'}
  def run(t,n):
   args=cmd(tags[t],n)
   fam=args[0].name.split('-')[0];image=images[fam];args[0]=image.select(tags[t])
   return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',*args],text=True).split()))
  warm={t:run(t,1)for t in tags};assert all(x[2:-1]==warm['base'][2:-1]for x in warm.values())
  n=max(1,math.ceil(15e6/min(v[0]for v in warm.values())));checks={t:run(t,n)[2:]for t in tags}
  assert checks['fixed']==checks['fixed+copy'] and checks['base']==checks['base+copy']
  assert checks['matched']==checks['fixed']==checks['matched+copy']
  rng=random.Random('segments/'+name);order=list(tags);blocks=[]
  for _ in range(visits):
   rng.shuffle(order);b={}
   for t in order+order[::-1]:
    v=run(t,n);assert v[2:]==checks[t];row=b.setdefault(t,[0,0]);row[0]+=v[0];row[1]+=v[1]
   blocks.append(b)
  return dict(n=n,checks=checks,blocks=blocks)
 timing={};records={}
 for key,case in cases.items():
  mode,blob,ext,bits=case;name=key.split('/')[0]
  if mode==0:
   records[name]={}
   for route in ('public','fixed'):
    lines=[list(map(int,x.split()))for x in sp.check_output([w/('records-'+route),w/'base.so',w/'fixed.so',blob,ext,str(bits)],text=True).splitlines()]
    assert len(lines)==8 and all(z==lines[4]for z in lines[4:]);records[name][route]=dict(corrections=lines[:4],counts=lines[4]);save('string-records',records)
  for route in ('private','capstone'):
   args=lambda t,n:[w/('x86-'+t),route,str(mode),str(n),blob,ext,str(bits)]
   freq=35 if name in ('libmvec-amd64','putty-32-0.85','jpeg-avx2-i386')else 17
   row=measure(route+'/'+key,args,freq)
   if mode!=2:assert row['checks']['base']==row['checks']['fixed']
   if row['checks']['base']!=row['checks']['fixed']:
    assert any(records[name]['fixed'if route=='private'else'public']['corrections'][1][:2])
   timing[route+'/'+key]=row;save('timings',timing)
 for f in foreign:
  for mode in (0,1,2):
   name='foreign/'+f['name']+'/'+str(mode);args=lambda t,n:[w/('foreign-'+t),f['arch'],w/(f['name']+'.text'),str(mode),str(n)]
   row=measure(name,args,17);assert row['checks']['base']==row['checks']['fixed'];timing[name]=row;save('timings',timing)
 assert len(timing)==51


 save('image-pages',{k:v.receipt() for k,v in images.items()})
