"""Build actual mixed public clients (not shadow copies) with and without section GC. Compare the changed records and both cache directions."""
from pathlib import Path
import openblas,json,hashlib,shutil,subprocess as sp,tempfile,os
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda p:json.loads(p.read_bytes())
doc=rd(r/'source.json')
def get(*a):return sp.check_output(a,text=True).strip()
def sha(s):return hashlib.sha256(s).hexdigest()
def save(k,data):(ev/(k+'.json')).write_text(json.dumps(data,indent=2)+'\n')
assert sha((r/'stream.c').read_bytes())==doc['stream']['sha256']
assert get('git','-C',src,'rev-parse','HEAD')==doc['checkout']
for tag,node in doc['stages'].items():
 data=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
 assert sha(data)==node['sha256']and get('git','-C',src,'write-tree')==node['from_tree']
 sp.run(['git','-C',src,'apply','--index','-'],input=data,check=True)
 assert get('git','-C',src,'write-tree')==node['tree']
work=Path(tempfile.mkdtemp(prefix='fold-'))
try:
 source=doc['fields']
 for k,v in source['hashes'].items():assert sha((r/k).read_bytes())==v
 assert sha((r/'undo-vex.patch').read_bytes())==doc['vex']['reverse']
 oracle=work/'prior';oracle.mkdir()
 env=dict(os.environ,GIT_INDEX_FILE=str(work/'parent.index'))
 def index(*a):return sp.check_output(['git','-C',src,*a],env=env,text=True).strip()
 index('read-tree',node['tree'])
 index('apply','--cached',r/'undo-vex.patch')
 assert index('write-tree')==doc['vex']['oracle']['tree']
 index('checkout-index','--all','--prefix='+str(oracle)+'/')
 cases,frozen=openblas.prepare(work,rd(r/'openblas.json'))
 assert len(cases)==5 and sum(len(x['names'])for x in frozen.values())==290
 save('inputs',frozen)
 def run(args):
  with sp.Popen(args,stdout=sp.PIPE,stderr=sp.PIPE) as process:
   stream=hashlib.sha256();size=0
   while data:=process.stdout.read(262144):
    stream.update(data);size+=len(data)
   line=process.stderr.read()
   assert not process.wait()and size>0,(args,line[:512])
   rr=json.loads(line)
   return dict(sha=stream.hexdigest(),bytes=size,counts=[rr['accepted'],rr['rejected']])
 def profile(args,b):
  f=b/'cg.data'
  val=['valgrind','--quiet','--tool=callgrind','--dump-instr=yes','--dump-line=no','--compress-pos=no','--compress-strings=no','--callgrind-out-file='+str(f),'--log-file='+str(b/'cg.log')]
  check=run(val+args)
  counts=dict(X86_writeATT32Legacy=0,cs_decode_full_insn=0)
  name=None
  for line in f.read_text(errors='replace').splitlines():
   if line.startswith('cfn='):name=line[4:]
   if line.startswith('calls=')and name in counts:counts[name]+=int(line[6:].split()[0])
  f.unlink()
  return dict(calls=counts,stats=check)
 flags=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF']
 flags+=['-DCAPSTONE_'+k+'_SUPPORT=ON'for k in ['ARM','AARCH64','MIPS','PPC','X86','RISCV']]
 partial=0;states={}
 for tag,path in [('prior',oracle),('entry',src)]:
  p=work/('build-'+tag);p.mkdir()
  (p/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(probe C CXX)\nadd_subdirectory("'+str(path)+'" capstone)\nadd_executable(snapshot "'+str(r/'snapshot.cpp')+'")\ntarget_compile_features(snapshot PRIVATE cxx_std_20)\ntarget_link_libraries(snapshot PRIVATE capstone_static m)\n')
  for shape in ('mixed-static','mixed-static-gc'):
   b=p/shape
   ext=['-DCMAKE_C_FLAGS=-ffunction-sections -fdata-sections','-DCMAKE_EXE_LINKER_FLAGS=-Wl,--gc-sections']if shape.endswith('-gc')else []
   sp.run(['cmake','-G','Ninja','-S',p,'-B',b,*flags,*ext],check=True)
   sp.run(['cmake','--build',b,'--target','snapshot','--parallel','4'],check=True)
   exe=b/'snapshot';symbols={line.split()[-1]:line.split()for line in get('nm','--defined-only','-S',exe).splitlines()if len(line.split())==4}
   need=['cs_disasm_iter','cs_select_public_iter','X86_disasmIterPrepared32','X86_decodeATT32Record','X86_writeATT32Legacy','__wrap_X86_option']
   assert set(need)<=set(symbols) and int(symbols[need[4]][1],16)==2660
   blob=b/'legacy.bin'
   sp.run(['objcopy','-O','binary','-j','.cs_x86_att_legacy32',exe,blob],check=True)
   data=blob.read_bytes();assert len(data)==7457
   bound=source['tables'][tag]
   assert sha(data[2672:7280])==bound,(len(data),sha(data[2672:7280]),bound)
   record=states[tag+'/'+shape]=dict(sha=sha(exe.read_bytes()),flags=flags+ext,table=bound,symbols={k:symbols[k][:2]for k in need},snapshots={},calls={})
   for key,(text,extents,bits) in cases.items():
    for syntax in ('intel','att'):
     for detail in ('0','1'):
      for mode in ('0','1'):
       label='/'.join([key,syntax,detail,mode])
       args=[exe,bits,str(int(syntax=='att')),'1',detail,mode,text]
       actual=record['snapshots'][label]=run(args)
       if mode=='0':
        assert actual['counts']==source['counts'][key],(actual,label)
        if syntax=='att' and detail=='1' and bits=='32':
         z=record['calls'][key]=profile(args,b)
         print(tag,shape,key,z,flush=True)
         assert z['stats']==actual
       else:assert sum(actual['counts'])==frozen[key]['bytes']
    save('clients',states)
   assert len(record['snapshots'])==40 and len(record['calls'])==2
   expected=states['prior/mixed-static']['snapshots']
   drift=[key for key,value in record['snapshots'].items()if value!=expected[key]]
   assert not drift,(tag,shape,drift)
   print(tag,shape,'all fields verified',flush=True)
   partial+=sum(x.stat().st_size for x in b.rglob("*") if x.is_file()and not x.is_symlink())
   shutil.rmtree(b)
 assert len({x['sha']for x in states.values()})==4
 save('complete',doc)
finally:
 total=sum(f.stat().st_size for f in work.rglob('*')if f.is_file()and not f.is_symlink())
 shutil.rmtree(work);save('cleanup',dict(removed=not work.exists(),bytes=total+locals().get("partial",0)))
