from pathlib import Path
import hashlib,json,os,platform,shutil,struct,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;s=r.parent/'source';e=r.parent/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
def get(*a):return sp.check_output([str(v)for v in a],text=True)
def go(*a):sp.run([str(v)for v in a],check=True)
def save(n,z):(e/(n+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def sha(v):return hashlib.sha256(v).hexdigest()
q=rd(r/'scoped-text.json')
def select(stage):
 go('git','-C',s,'restore','--source=HEAD','--worktree','--staged','--','.')
 for name in ({'base':[],'control':[],'scoped':['scoped-text']}[stage]):
  spec=rd(r/(name+'.json'));v=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+name+'.patch']);assert sha(v)==spec['sha256']
  f=w/'input.patch';f.write_bytes(v);go('git','-C',s,'apply','--index',f);assert get('git','-C',s,'write-tree').strip()==spec['tree']
def sections(p):
 v=p.read_bytes()
 big=v[:4]==bytes.fromhex('0000ffff')
 start=56 if big else 20+struct.unpack_from('<H',v,16)[0]
 count=struct.unpack_from('<I' if big else '<H',v,44 if big else 2)[0]
 sym_offset,symbols=struct.unpack_from('<II',v,48 if big else 8)
 stride=20 if big else 18
 strings=sym_offset+stride*symbols
 rows={}
 for i in range(count):
  name,_,_,length,ptr,rel,lin,nrel,nlin,flags=struct.unpack_from('<8sIIIIIIHHI',v,start+40*i)
  name=name.rstrip(bytes(1)).decode('ascii')
  if name.startswith('/'):
   k=strings+int(name[1:]);name=v[k:v.index(bytes(1),k)].decode('ascii')
  assert nrel!=65535 and nlin==0
  data=v[ptr:ptr+length] if ptr else b''
  rows[str(i)+'/'+name]=dict(flags=flags,size=length,content=sha(data),relocations=sha(v[rel:rel+10*nrel]) if nrel else None)
 return rows
def content(p):
 v=p.read_bytes()
 if v[:4]==bytes.fromhex('0000ffff'):return sha(v[:8]+bytes(4)+v[12:])
 return sha(v[:4]+bytes(4)+v[8:])
w=Path(tempfile.mkdtemp());results={};host=platform.system();prof=os.environ['SCAN_PROFILE']
try:
 for tag,isa,kind,diet,shared in [('arm-debug','AARCH64','Debug',False,False)]:
  b=w/'build';variants={}
  flags=['-DCMAKE_BUILD_TYPE='+kind,'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_'+isa+'_SUPPORT=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS='+('ON'if shared else'OFF'),'-DCAPSTONE_BUILD_DIET='+('ON'if diet else'OFF'),'-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF']
  if prof in ('gcc','clang'):flags+=['-DCMAKE_C_COMPILER='+prof,'-DCMAKE_CXX_COMPILER='+('g++'if prof=='gcc'else'clang++')]
  units=['sstream','instruction_bytes','mapping']
  for stage in ('base','control','scoped'):
   select(stage)
   if stage=='base':go('cmake','-G','Ninja','-S',s,'-B',b,*flags)
   go('cmake','--build',b,'--target','capstone_static',*(['capstone_shared']if shared else[]),*units,'--parallel','4')
   out=get('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$');assert '100% tests passed' in out
   files=[p for p in b.rglob('cs.c.*') if p.suffix.lower()in('.o','.obj')];assert len(files)==1,files
   cfg=next(v for v in rd(b/'compile_commands.json')if Path(v['file']).name=='cs.c')
   enabled='CAPSTONE_SPLIT_ALIAS_TEXT'in cfg['command'] or 'CAPSTONE_AARCH64_SPLIT_ALIAS_VIEW'in cfg['command']
   assert not enabled and host=='Windows' and cfg['command']
   import re
   command=cfg['command'];directory=cfg['directory'];p=files[0]
   regular=sections(p);raw=content(p)
   # Rebuild with embedded CodeView types to compare the unlinked object independently of the PDB.
   cmd,n=re.subn(r'(?i)([/-])zi(?=\s|$)',r'\g<1>Z7',command);assert n==1,command
   sp.run(cmd,cwd=directory,check=True)
   variants[stage]=dict(command=command,directory=directory,object=raw,sections=regular,embedded=content(p),embedded_sections=sections(p),enabled=enabled,tests=out,native=None)
   p.unlink() # force the original compiler flags on the next iteration, including the unchanged control
   save('variants',variants)
  def link_info(k,v):
   return k.split('/',1)[1]=='.chks64' and v['flags'] & 0xa00==0xa00
  def runtime(z):
   return {k:v for k,v in z.items() if not k.split('/',1)[1].startswith('.debug') and not link_info(k,v)}
  base=variants['base']
  diffs={}
  for name in ('base','control','scoped'):
   v=variants[name];assert v['command']==base['command'] and v['directory']==base['directory'] and v['enabled']==False
   assert set(v['sections'])==set(base['sections']) and runtime(v['sections'])==runtime(base['sections'])
   assert runtime(v['embedded_sections'])==runtime(base['embedded_sections'])
   diffs[name]={s:[k for k,p in v[s].items() if p!=base[s].get(k)] for s in ('sections','embedded_sections')}
  same_embedded=(variants['scoped']['embedded']==base['embedded'])
  assert variants['control']['embedded']==base['embedded']==variants['scoped']['embedded']
  assert diffs['scoped']['sections']==diffs['control']['sections'] and not diffs['scoped']['embedded_sections']
  save('debug-proof',dict(command_equal=True,runtime_equal=True,embedded_equal=same_embedded,section_differences=diffs,variants=variants))
  results[tag]=dict(active=False,equal_object=True,native=False,embedded_equal=same_embedded,variants=variants);save('profiles',results)
  shutil.rmtree(b)
 save('complete',dict(complete=True,source=q,host=host,native=platform.machine(),compiler_profile=prof,profiles=len(results)))
finally:
 n=sum(p.stat().st_size for p in w.rglob('*')if p.is_file()and not p.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

