#!/usr/bin/env python3
"""Read-only post-link evidence on an existing world/ pair (ELF64 little-endian)."""
import argparse, collections, csv, gzip, hashlib, json, os, re, shlex, shutil, statistics, struct, subprocess, tempfile
from pathlib import Path
from bisect import bisect_right

def need(v,msg):
 if not v: raise ValueError(msg)
def sha(b):return hashlib.sha256(b).hexdigest()
def fsha(p):
 with p.open('rb') as f:
  h=hashlib.sha256()
  for x in iter(lambda:f.read(1<<20),b''):h.update(x)
  return h.hexdigest()
def cmd(xs,cwd=None,**kw):return subprocess.check_output([str(x)for x in xs],cwd=cwd,**kw)
def put(p,x):p.write_text(json.dumps(x,indent=1,sort_keys=True)+'\n')
def zipped(p,rows):
 with gzip.open(p,'wt')as f:
  for r in rows:f.write(json.dumps(r,sort_keys=True)+'\n')
def asc(b,i):
 if not b:return ''
 return b[i:b.index(b'\0',i)].decode(errors='replace')
class Elf:
 def __init__(self,b):
  self.b=b;need(b[:6]==b'\x7fELF\x02\x01','expected ELF64 little endian')
  typ,self.arch=struct.unpack_from('<HH',b,16);self.typ=typ
  sh=struct.unpack_from('<Q',b,40)[0]; sz,n,si=struct.unpack_from('<HHH',b,58);need(sz==64 and n>0 and si<n,'missing section table')
  self.secs=[]
  for i in range(n):
   name,t,fl,addr,off,size,ln,inf,al,en=struct.unpack_from('<IIQQQQIIQQ',b,sh+sz*i)
   self.secs.append(dict(nameoff=name,t=t,fl=fl,addr=addr,off=off,size=size,ln=ln,inf=inf,en=en))
  strings=self.bytes(si)
  for s in self.secs:s['name']=asc(strings,s['nameoff'])
  self.sy={};self.rel=collections.defaultdict(list)
  for i,s in enumerate(self.secs):
   if s['t']!=2:continue
   strs=self.bytes(s['ln']);arr=[]
   for k in range(s['off'],s['off']+s['size'],s['en']):
    name,info,oth,j,v,sz=struct.unpack_from('<IBBHQQ',b,k)
    arr.append(dict(n=asc(strs,name),t=info&15,bind=info>>4,sec=j,v=v,size=sz))
   self.sy[i]=arr
  for i,s in enumerate(self.secs):
   if s['t']!=4 or s['ln']not in self.sy:continue
   for k in range(s['off'],s['off']+s['size'],s['en']):
    off,inf,add=struct.unpack_from('<QQq',b,k);sym=self.sy[s['ln']][inf>>32]
    self.rel[s['inf']].append((off,inf&0xffffffff,add,sym['n'] or (self.secs[sym['sec']]['name'] if 0<sym['sec']<len(self.secs) else '')))
  self.symbols=[x for a in self.sy.values() for x in a if 0<x['sec']<len(self.secs)]
 def bytes(self,j):
  s=self.secs[j];return self.b[s['off']:s['off']+s['size']] if s['t']!=8 else b''
 def symbytes(self,s):
  sec=self.secs[s['sec']];off=sec['off']+s['v']-sec['addr'];return self.b[off:off+s['size']]
 def funcs(self):
  return [s for s in self.symbols if s['t']==2 and s['size'] and self.secs[s['sec']]['fl']&4]
# x86-64 relocation field widths, not instruction sizes. No masking of unknown relocations;
# relaxations outside these exact bytes are reported unresolved rather than normalized away.
W={1:8,2:4,4:4,9:4,10:4,11:4,24:8,41:4,42:4}
def masked(b,rels):
 out=bytearray(b)
 for r in rels:
  if r[1] not in W:return None
  off,w=r[0],W[r[1]]
  if off<0 or off+w>len(b):return None
  out[off:off+w]=b'\0'*w
 return sha(out)
def fnmap(e):
 a=collections.defaultdict(list)
 for s in e.funcs():a[s['n']].append(s)
 return a
def archive(p):
 # Inventory every actual member in order, including duplicates; never run ar extraction.
 b=p.read_bytes();need(b[:8]==b'!<arch>\n',f'not a regular archive: {p}')
 a=[];names=b'';pos=8
 while pos<len(b):
  need(b[pos+58:pos+60]==b'`\n','ar header');n=b[pos:pos+16].decode().strip();sz=int(b[pos+48:pos+58]);start=pos+60;data=b[start:start+sz];pos=start+sz+(sz&1)
  if n=='//':names=data;continue
  if n in ('/','/SYM64/'):continue
  if re.fullmatch(r'/\d+',n):
   s=int(n[1:]);n=names[s:names.index(b'/\n',s)].decode()
  elif n.startswith('#1/'):
   l=int(n[3:]);n=data[:l].rstrip(b'\0').decode();data=data[l:]
  else:n=n.rstrip('/')
  a.append((n,len(data),sha(data)))
 return a
def canonical(world,d,k,s):
 return s.replace(str(world/('capstone-'+k)),'<SRC>').replace(str(d),'<BUILD>').replace('capstone-'+k+'/','<SRC>/')
def buildinfo(root,k,raw_deps_cache):
 d=root/'build'/k;src=root/('capstone-'+k);world=d/'world'
 need(world.is_file() and (root/'build'/('world-'+k)).is_file(),'missing world build')
 need(fsha(world)==fsha(root/'build'/('world-'+k)),'archived world differs from linked output')
 objects={}
 for p in sorted(d.rglob('*')):
  if p.is_file() and p.suffix in ('.o','.obj'):objects[str(p.relative_to(d))]=fsha(p)
 ars={str(p.relative_to(d)):archive(p) for p in sorted(d.rglob('*.a'))}
 link=cmd(['ninja','-t','commands','world'],d,text=True).splitlines()[-1]
 tokens=shlex.split(link);external={}
 for t in tokens:
  p=Path(t);p=p if p.is_absolute() else d/p
  if p.is_file() and p.suffix=='.a' and not p.resolve().is_relative_to(d.resolve()):external[str(p.resolve())]=fsha(p)
 # Index ninja's OWN dependency records and hash the input bytes, not normalized file names alone.
 dd={};cur=None;deps=cmd(['ninja','-t','deps'],d,text=True)
 for l in deps.splitlines():
  if not l.strip():continue
  if not l.startswith(' '):
   cur=l.split(': #deps ',1)[0];dd[cur]=[];continue
  p=Path(l.strip());p=p if p.is_absolute() else d/p;p=p.resolve()
  if p not in raw_deps_cache:raw_deps_cache[p]=fsha(p) if p.is_file() else None
  dd[cur].append((canonical(root,d,k,str(p)),raw_deps_cache[p]))
 dd={canonical(root,d,k,key):sorted(set(v)) for key,v in dd.items() if key in objects}
 commands=cmd(['ninja','-t','commands','world'],d,text=True).splitlines()
 # Includes common compiler-injected DSOs, LD interpreter and runtime DSO identities (ASLR addresses omitted).
 dynamic=cmd(['readelf','-dW',world],text=True)
 ldd=cmd(['ldd',world],text=True) if 'NEEDED' in dynamic else ''
 libs={s:fsha(Path(s))for s in re.findall(r'(/\S+) \(0x[0-9a-f]+\)',ldd) if Path(s).is_file()}
 # CMake builds world from direct .o arguments as well as archives, even
 # when utility targets (audit only on word) remain in its build directory.
 direct=[str((d/t).resolve().relative_to(d.resolve()))for t in tokens if t.endswith('.o') and (d/t).is_file() and (d/t).resolve().is_relative_to(d.resolve())]
 return dict(binary=fsha(world),world_direct_objects=sorted(direct),objects=objects,archives=ars,deps=dd,commands=[canonical(root,d,k,t)for t in commands],link=canonical(root,d,k,link),external=external,needed=re.findall(r'\(NEEDED\).*?\[(.*?)\]',dynamic),runtime=libs)
def relevant(n):
 return bool(re.search(r'^(?:AArch64|PPC|cs_|arch_|MCInst_|map_|print[A-Z]|decode|add_cs_|SStream|append)',n) or 'capstone_' in n)
def target(e,syms,starts,x):
 # Do not mistake function padding / gap for a resolved referent.
 i=bisect_right(starts,x)-1
 if i>=0:
  s=syms[i]
  if s['v']==x or x<s['v']+s['size']:return [s['n'],x-s['v']]
 for s in e.secs:
  if s['fl']&2 and s['addr']<=x<s['addr']+s['size']:return [s['name'],x-s['addr']]
 return None
def compare_link(root,a,b,info,active,out):
 ds=[];es=[];allf=[];sy=[];starts=[]
 for k in (a,b):
  d=root/'build'/k;ds.append(d);e=Elf((d/'world').read_bytes());es.append(e);allf.append(fnmap(e))
  q=sorted((z for z in e.symbols if z['t']in (1,2) and z['n']),key=lambda z:(z['v'],z['size'],z['bind']));sy.append(q);starts.append([z['v']for z in q])
 allnames=allf[0].keys()|allf[1].keys()
 moved=[];details=[];fixes=[];extra=[];changed=set()
 for n in sorted(allnames):
  aa,bb=allf[0].get(n,[]),allf[1].get(n,[])
  if len(aa)!=1 or len(bb)!=1:extra.append([n,[u['v']for u in aa],[u['v']for u in bb]]);continue
  x,y=aa[0],bb[0];ha,hb=sha(es[0].symbytes(x)),sha(es[1].symbytes(y))
  if (x['v'],ha)!=(y['v'],hb):moved.append([n,x['v'],y['v'],y['v']-x['v'],x['size'],y['size'],ha==hb])
  if ha!=hb:changed.add(n)
 zipped(out/'all-function-deltas.jsonl.gz',moved);zipped(out/'unpaired-functions.jsonl.gz',extra)
 names=changed|set(active)
 # Collect object-level origins only for functions of interest, before inspecting linked code changes.
 plan=collections.defaultdict(list)
 for ob in sorted(info[0]['objects'].keys() & info[1]['objects'].keys()):
  if 'capstone' not in ob and 'world.dir' not in ob and ob.count('/')>0:continue
  e=Elf((ds[0]/ob).read_bytes())
  for s in e.funcs():
   n=s['n']
   if n not in names:continue
   r=[(k-s['v'],t,ad,tar)for k,t,ad,tar in e.rel[s['sec']] if s['v']<=k<s['v']+s['size']]
   plan[n].append((ob,s['size'],r,masked(e.symbytes(s),r) if e.arch==62 else None))
 coverage=collections.Counter()
 for n in sorted(names):
  if not relevant(n) and n not in active and not plan.get(n):continue
  if len(allf[0].get(n,[]))!=1 or len(allf[1].get(n,[]))!=1:continue
  x,y=allf[0][n][0],allf[1][n][0];old,new=es[0].symbytes(x),es[1].symbytes(y)
  row=dict(name=n,word=x['v'],start=y['v'],delta=y['v']-x['v'],sampled=n in active,old_len=len(old),new_len=len(new))
  c=plan[n]
  if old==new:status='identical-bytes'
  elif len(c)!=1:status='unknown-or-ambiguous-object-origin'
  else:
   ob,sz,rels,original=c[0];row['object']=ob
   if info[0]['objects'][ob]!=info[1]['objects'][ob]:status='changed-input-object'
   elif es[0].arch!=62:status='unsupported-relocation-machine'
   elif sz!=len(old) or sz!=len(new):status='linked-size-differs'
   elif original and original==masked(old,rels)==masked(new,rels):
    status='only-input-relocation-fields-differ'
    for off,t,ad,tar in rels:
     w=W[t]
     if old[off:off+w]==new[off:off+w]:continue
     f=dict(function=n,offset=off,type=t,addend=ad,input_target=tar,before=old[off:off+w].hex(),after=new[off:off+w].hex())
     if t in (2,4,24): # R_X86_64_PC{32,64}, PLT32; the resolved ELF referent is S=encoded+P-A
      u=int.from_bytes(old[off:off+w],'little',signed=True)+x['v']+off-ad
      v=int.from_bytes(new[off:off+w],'little',signed=True)+y['v']+off-ad
      f.update(word_target=u,start_target=v,word_resolution=target(es[0],sy[0],starts[0],u),start_resolution=target(es[1],sy[1],starts[1],v))
     fixes.append(f)
   else:status='nonrelocation-or-unresolved-linker-relaxation'
  row['reason']=status;details.append(row);coverage[status]+=1
 zipped(out/'relevant-function-deltas.jsonl.gz',details);zipped(out/'verified-changed-fixups.jsonl.gz',fixes)
 return dict(one_to_one_abi_names=len(allnames)-len(extra),unpaired=len(extra),moved_or_changed=len(moved),different_bytes=len(changed),mapped=dict(coverage),verified_changed_fields=len(fixes))
def cgprofile(path):
 # file format positions: line, events: Ir; fn/cfn share name compression.
 names={};counts=collections.Counter();edges=collections.Counter();fn=None;callee=None;calls=None;ev=[];positions=[];obj=None;objs={};cobj=None;irs=None
 def expand(s,cache):
  m=re.fullmatch(r'\((\d+)\)(?:\s+(.*))?',s)
  if not m:return s
  i=int(m[1])
  if m[2] is not None:cache[i]=m[2]
  return cache[i]
 for l in path.open(errors='replace'):
  l=l.strip()
  if not l:continue
  if l.startswith('events:'):ev=l.split()[1:];irs=ev.index('Ir')
  elif l.startswith('positions:'):positions=l.split()[1:]
  elif l.startswith('ob='):obj=expand(l[3:],objs)
  elif l.startswith('cob='):cobj=expand(l[4:],objs)
  elif l.startswith('fn='):fn=expand(l[3:],names);callee=calls=None
  elif l.startswith('cfn='):callee=expand(l[4:],names)
  elif l.startswith('calls='):calls=int(l[6:].split()[0])
  elif l[0]in '0123456789*+-' and fn is not None and irs is not None:
   words=l.split();posn=len(positions) or 1
   cost=int(words[posn+irs])if len(words)>posn+irs else 0
   if calls is None:counts[(obj,fn)]+=cost
   else:
    if callee:edges[(obj,fn,cobj or obj,callee)]+=calls
    calls=callee=cobj=None
 return counts,edges
def trace(world,k,out,limit,fixture=False):
 exe=(world/'build'/k/'world'); counts={};arcs={};sem={}
 sets=['a64','ppc'] if not fixture else ['fixture']
 with tempfile.TemporaryDirectory(dir=out)as tmp:
  d=Path(tmp)
  for arch in sets:
   t=d/('trace-'+arch);prefix=d/('prefix-'+arch)
   if not fixture:
    p=world/'samples'/('arm64-bash.text' if arch=='a64'else 'ppc64el-bash.text')
    manifests=list((world/'evidence').glob('manifest*.json'));need(bool(manifests),'missing sample manifest')
    meta=[q for m in manifests for q in json.loads(m.read_text()) if q.get('name')==p.stem]
    need(len(meta)==1 and meta[0]['text_sha256']==fsha(p),'sample identity mismatch '+str(p))
    with p.open('rb')as f:prefix.write_bytes(f.read(limit))
    args=['capstone',arch,'detail','1',str(prefix)]
   else:args=[]
   stdout=cmd(['valgrind','--tool=callgrind','--quiet','--compress-strings=yes','--collect-jumps=no','--dump-instr=no','--callgrind-out-file='+str(t),exe,*args],world,text=True,stderr=subprocess.PIPE)
   duration=None
   if not fixture:
    j=json.loads(stdout);sem[arch]={key:j[key] for key in ('lib','arch','mode','bytes','ok','bad','sum','repeats')};sem[arch]['prefix_sha256']=fsha(prefix);need(j['ok']>0,'empty trace')
   c,e=cgprofile(t)
   # A world image contains private Capstone AND public fixture functions; retain
   # all nonzero exclusive costs in this image, no libc/C++ async work.
   rows={n:v for (ob,n),v in c.items() if ob and Path(ob).resolve()==exe.resolve() and v>0}
   edges=[(u,v,k0)for (ob,u,co,v),k0 in e.items()if ob and co and Path(ob).resolve()==exe.resolve() and Path(co).resolve()==exe.resolve() and k0>0]
   counts[arch]=rows;arcs[arch]=edges
   need(rows,'callgrind did not identify this image (do not infer absence from an empty profile)')
   if fixture:
    need('AArch64_fixture' in rows and 'PPC_fixture' not in rows,'fixture active/dead control incorrect')
   if arch=='a64':
    need(any(n.startswith('AArch64_') for n in rows),'no AArch64 dynamic callback')
    need(not any(n.startswith('PPC_') for n in rows),'PPC functions executed during traced A64 subject')
   if arch=='ppc':need(any(n.startswith('PPC_') for n in rows),'PPC dynamic positive control absent')
   with gzip.open(out/f'{k}-{arch}-trace.gz','wb')as f:f.write(t.read_bytes())
 return counts,arcs,sem
def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--world',default='.');ap.add_argument('--output',default=None);ap.add_argument('--trace',action='store_true');ap.add_argument('--trace-bytes',type=int,default=65536);ap.add_argument('--fixture',action='store_true',help='local two-build audit self-test ONLY');args=ap.parse_args()
 world=Path(args.world).resolve();out=(world/'evidence/sparse-link' if not args.output else Path(args.output).resolve());out.mkdir(parents=True,exist_ok=True)
 need(args.trace_bytes>=4096,'small traces are not representative'); labels=['word','start']if args.fixture else ['next','perf','word','start']
 refs=world/'evidence/rivals.txt'
 if not args.fixture:
  m=refs.read_text();need('capstone-word-tree f4ba86aa22abda298faa3ed6a21c7397679f2f9d' in m and 'capstone-start-tree e09e17252face6fe926cdc430455ee2b0538c974' in m,'wrong pair')
  # Never git write-tree or update-index. Verify the staged tree matches the
  # requested immutable tree, and the working bytes still agree with its index.
  for k,t in [('word','f4ba86aa22abda298faa3ed6a21c7397679f2f9d'),('start','e09e17252face6fe926cdc430455ee2b0538c974')]:
   src=world/('capstone-'+k); env=dict(os.environ,GIT_OPTIONAL_LOCKS='0')
   cmd(['git','--no-optional-locks','diff','--quiet','--'],src,env=env)
   # A staged tree may be synthetic/uncommitted; compare its (mode, blob, path)
   # vector to the tree id in refs using Git's tree encoding without creating git objects.
   entries=cmd(['git','ls-files','--stage','-z'],src,env=env);tree={}
   for ent in entries.split(b'\0'):
    if not ent:continue
    st,n=ent.split(b'\t',1);mode,oid,stage=st.split();need(stage==b'0','conflicted index');node=tree;parts=n.split(b'/')
    for x in parts[:-1]:node=node.setdefault(x,{})
    node[parts[-1]]=(mode,bytes.fromhex(oid.decode()))
   def oid(node):
    chunks=[]
    for key,v in sorted(node.items(),key=lambda kv:kv[0]+(b'/'if isinstance(kv[1],dict)else b'')):
     mo,hash_=(b'40000',oid(v)) if isinstance(v,dict)else v
     chunks.append(mo+b' '+key+b'\0'+hash_)
    b=b''.join(chunks);return hashlib.sha1(b'tree '+str(len(b)).encode()+b'\0'+b).digest()
   need(oid(tree).hex()==t,'tree/index mismatch '+k)
 cache={};infos={k:buildinfo(world,k,cache) for k in labels}; olds,news=infos['word'],infos['start']
 for k,inf in infos.items():
  with gzip.open(out/(k+'-inventory.json.gz'),'wt')as f:json.dump(inf,f,sort_keys=True)
 def delta(x,y):
  return [k for k in sorted(x.keys()|y.keys()) if x.get(k)!=y.get(k)]
 oi,oj=olds['objects'],news['objects'];diff=delta(oi,oj)
 a,b=olds['archives'],news['archives'];ar={}
 for n in sorted(a.keys()|b.keys()):
  aa=a.get(n,[]);bb=b.get(n,[]); ar[n]=dict(same_order=[x[0]for x in aa]==[x[0]for x in bb],differing_members=[(i,x,y)for i,(x,y)in enumerate(zip(aa,bb)) if x!=y],len_word=len(aa),len_start=len(bb))
 both=sorted(oi.keys()&oj.keys());missing=sorted(oi.keys()^oj.keys())
 dx,dy=olds['deps'],news['deps'];depchanges={}
 for n in dx.keys()&dy.keys():
  z=delta(dict(dx[n]),dict(dy[n]))
  if z:depchanges[n]=z
 summary=dict(fixture=args.fixture,files={k:v['binary']for k,v in infos.items()},input_objects=dict(common=len(both),differences=[n for n in diff if n in both],unpaired=missing),archives=ar,dependency_changes=depchanges,unpaired_dep_records=sorted(dx.keys()^dy.keys()),external_link_archives_equal=olds['external']==news['external'],world_direct_objects_equal=olds['world_direct_objects']==news['world_direct_objects'] and all(oi.get(n)==oj.get(n)for n in olds['world_direct_objects']),runtime_libraries_equal=olds['runtime']==news['runtime'],needed_equal=olds['needed']==news['needed'],canonical_link_command_equal=olds['link']==news['link'],canonical_build_command_set_equal=sorted(olds['commands'])==sorted(news['commands']))
 need(bool(both) and bool(olds['objects']) and bool(olds['archives']),'missing input object/archive proof');put(out/'source-summary.json',summary)
 active={}
 if args.trace:
  need(shutil.which('valgrind'),'--trace requested but valgrind unavailable; no dynamic proof')
  prof={k:trace(world,k,out,args.trace_bytes,args.fixture) for k in ('word','start')}
  for k,(c,edges,sem) in prof.items():put(out/(k+'-dynamic.json'),dict(exclusive_Ir=c,dynamic_edges=edges,semantic=sem))
  need(prof['word'][2]==prof['start'][2],'trace semantic outputs differ')
  label='fixture' if args.fixture else 'a64'
  active=set(prof['word'][0][label])|set(prof['start'][0][label])
 if active:
  image=Elf((world/'build/word/world').read_bytes())
  mangled=sorted(set(s['n']for s in image.funcs() if s['n'].startswith('_Z')))
  if mangled:
   dem=cmd(['c++filt'],input='\n'.join(mangled)+'\n',text=True).splitlines()
   active.update(s for s,t in zip(mangled,dem) if t in active)
 summary['trace']=bool(args.trace);summary['compared_link']=compare_link(world,'word','start',[olds,news],active,out)
 summary['scope']='input/link identity and non-timed executed symbol membership; no CPI/cache/causal inference'
 put(out/'summary.json',summary); print('sparse-link audit ok;',len(both),'common objects;',len(diff),'different/unpaired,',len(depchanges),'dependency rows; binary function audit:',summary['compared_link'],flush=True)
if __name__=='__main__':main()
