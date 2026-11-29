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
 for name in ({'base':[],'reference':['broad-text'],'scoped':['scoped-text']}[stage]):
  spec=rd(r/(name+'.json'));v=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+name+'.patch']);assert sha(v)==spec['sha256']
  f=w/'input.patch';f.write_bytes(v);go('git','-C',s,'apply','--index',f);assert get('git','-C',s,'write-tree').strip()==spec['tree']
def content(p):
 v=p.read_bytes()
 if p.suffix.lower()!='.obj':return sha(v)
 # COFF's file timestamp is not part of a section. Debug information includes source checksums.
 if v[:4]==bytes.fromhex('0000ffff'):return sha(v[:8]+bytes(4)+v[12:])
 return sha(v[:4]+bytes(4)+v[8:])
w=Path(tempfile.mkdtemp());results={};host=platform.system();prof=os.environ['SCAN_PROFILE']
try:
 for tag,isa,kind,diet,shared in [('ppc','PPC','Release',False,False),('riscv','RISCV','Release',False,False),('arm','AARCH64','Release',False,False),('arm-diet','AARCH64','Release',True,False),('arm-shared','AARCH64','Release',False,True),('arm-debug','AARCH64','Debug',False,False)]:
  b=w/'build';variants={}
  flags=['-DCMAKE_BUILD_TYPE='+kind,'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_'+isa+'_SUPPORT=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS='+('ON'if shared else'OFF'),'-DCAPSTONE_BUILD_DIET='+('ON'if diet else'OFF'),'-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF']
  if prof in ('gcc','clang'):flags+=['-DCMAKE_C_COMPILER='+prof,'-DCMAKE_CXX_COMPILER='+('g++'if prof=='gcc'else'clang++')]
  units=['sstream','instruction_bytes','mapping']
  for stage in ('base','reference','scoped'):
   select(stage)
   if stage=='base':go('cmake','-G','Ninja','-S',s,'-B',b,*flags)
   go('cmake','--build',b,'--target','capstone_static',*(['capstone_shared']if shared else[]),*units,'--parallel','4')
   out=get('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$');assert '100% tests passed' in out
   files=[p for p in b.rglob('cs.c.*') if p.suffix.lower()in('.o','.obj')];assert len(files)==1,files
   cfg=next(v for v in rd(b/'compile_commands.json')if Path(v['file']).name=='cs.c')
   enabled='CAPSTONE_SPLIT_ALIAS_TEXT'in cfg['command'] or 'CAPSTONE_AARCH64_SPLIT_ALIAS_VIEW'in cfg['command']
   if prof=='clang' and host=='Linux' and tag=='arm':
    exe=b/'compare-timing';libs=list(b.rglob('libcapstone.a'));assert len(libs)==1
    go('clang++','-O3','-std=c++17','-I',s/'include',r/'split-timing.cpp',libs[0],'-lm','-o',exe)
    native=dict(archive=sha(libs[0].read_bytes()),program=sha(exe.read_bytes()),objects={x.relative_to(b).as_posix():content(x)for x in b.rglob('*.c.o')})
   else:native=None
   variants[stage]=dict(object=content(files[0]),enabled=enabled,native=native,tests=out)
  is_linux=prof=='clang'and host=='Linux'
  added=is_linux and tag=='arm' and platform.machine()=='x86_64'
  expected=added or (is_linux and (tag=='ppc' or (tag=='riscv'and platform.machine()=='aarch64')))
  assert variants['scoped']['enabled']==expected
  ref=variants['reference'if added else 'base'];match=variants['scoped']['object']==ref['object']
  if variants['scoped']['native'] is not None:assert variants['scoped']['native']==ref['native']
  want=added
  results[tag]=dict(active=want,equal_object=match,variants=variants);save('profiles',results)
  assert match,(tag,host)
  shutil.rmtree(b)
 save('complete',dict(complete=True,source=q,host=host,native=platform.machine(),compiler_profile=prof,profiles=len(results)))
finally:
 n=sum(p.stat().st_size for p in w.rglob('*')if p.is_file()and not p.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

