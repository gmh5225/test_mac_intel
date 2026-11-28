from pathlib import Path
import hashlib,json,math,os,random,statistics,subprocess as sp
def measure_all(r,w,cases,save):
 exe=w/'runner';alt=w/'field-runner';base_env=dict(os.environ);file=w/'record-addresses.json'
 prefix=['setarch',os.uname().machine,'-R'];handle=lambda *args,env:sp.check_output(args,text=True,env=env)
 controls={};timings={}
 for key,(mode,data,ranges,bits) in cases.items():
  sample=key.rsplit('/',1)[0]
  if sample not in ('putty-32-0.85','libmvec-amd64'):continue
  for route in (('private','fast') if mode==1 else ('private',)):
   def args(image,n):return [*prefix,image,route,str(mode),str(n),data,ranges,str(bits)]
   def run(image,n,env):return [int(x) for x in handle(*args(image,n),env=env).split()]
   warm=run(exe,1,base_env);n=max(1,math.ceil(10e6/warm[0]));sig=run(exe,n,base_env)[2:]
   assert run(alt,n,base_env)[2:]==sig
   lanes=list(range(0,64,8))+list(range(128,192,8))
   labels={};addresses={}
   for off in lanes:
    env=dict(base_env,ND_RECORD_LOCATION=str(off),ND_RECORD_AUDIT=str(file))
    assert run(alt,n,env)[2:]==sig
    addr,mn,ops=map(int,file.read_text().split());file.unlink()
    assert addr%4096==off and mn==addr+50 and ops==addr+82
    addresses[off]=[addr,mn,ops];labels[off]=dict(base_env,ND_RECORD_LOCATION=str(off))
   assert len({v[0]-k for k,v in addresses.items()})==1
   name=route+'/'+key;seed=random.Random(name);times=[]
   for i in range(17):
    order=lanes.copy();seed.shuffle(order);b={o:[]for o in lanes}
    for off in order+order[::-1]:
     x=run(alt,n,labels[off]);assert x[2:]==sig and min(x[:2])>0;b[off].append(x[:2])
    times.append({o:[sum(z) for z in zip(*t)]for o,t in b.items()})
   timings[name]=dict(rows=times,reps=n,sig=sig,attempts=sum(warm[2:4]),addresses=addresses)
   save('alignment-blocks',timings)
 assert len(timings)==8
 save('diagnostic-images',dict(original=hashlib.sha256(exe.read_bytes()).hexdigest(),probe=hashlib.sha256(alt.read_bytes()).hexdigest(),offsets=lanes,config='Both images use the same static libraries. Timings compare offsets within the single probe image.'))

