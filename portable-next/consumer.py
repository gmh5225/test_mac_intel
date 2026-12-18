"""Build actual mixed public clients (not shadow copies) with and without section GC. Compare the changed records and both cache directions."""
from pathlib import Path
import json,hashlib,shutil,subprocess as sp,tempfile,os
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
 (work/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(probe C)\nadd_subdirectory("'+str(src)+'" capstone)\nadd_executable(stream "'+str(r/'stream.c')+'")\ntarget_compile_options(stream PRIVATE -UNDEBUG)\ntarget_link_libraries(stream PRIVATE capstone_static m)\n')
 flags=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF']
 flags+=['-DCAPSTONE_'+k+'_SUPPORT=ON'for k in ['ARM','AARCH64','MIPS','PPC','X86','RISCV']]
 states={}
 for shape in ('mixed-static','mixed-static-gc'):
  b=work/shape
  ext=['-DCMAKE_C_FLAGS=-ffunction-sections -fdata-sections','-DCMAKE_EXE_LINKER_FLAGS=-Wl,--gc-sections']if shape.endswith('-gc')else []
  sp.run(['cmake','-G','Ninja','-S',work,'-B',b,*flags,*ext],check=True)
  sp.run(['cmake','--build',b,'--target','stream','--parallel','4'],check=True)
  exe=b/'stream';symbols={line.split()[-1]:line.split()for line in get('nm','--defined-only','-S',exe).splitlines()if len(line.split())==4}
  need=['cs_disasm_iter','cs_select_public_iter','X86_disasmIterPrepared32','X86_decodeATT32Record','X86_writeATT32Legacy','__wrap_X86_option']
  assert set(need)<=set(symbols) and int(symbols[need[4]][1],16)==2660
  blob=b/'legacy.bin'
  sp.run(['objcopy','-O','binary','-j','.cs_x86_att_legacy32',exe,blob],check=True)
  data=blob.read_bytes();assert len(data)==7457
  bound=doc['stream']['tables']
  assert sha(data[2672:7280])==bound,(len(data),sha(data[2672:7280]),bound)
  z=sp.run([exe],capture_output=True,text=True)
  if z.returncode or z.stderr:print(z.returncode,z.stderr[:2000],flush=True)
  assert z.returncode==0 and not z.stderr
  counts=list(map(int,z.stdout.split()));assert counts==doc['stream']['counts'],counts
  states[shape]=dict(sha=sha(exe.read_bytes()),flags=flags+ext,table=bound,symbols={k:symbols[k][:2]for k in need},counts=counts)
  print(shape,counts,flush=True)
  save('clients',states)
 assert states['mixed-static']['sha']!=states['mixed-static-gc']['sha']
 save('complete',doc)
finally:
 total=sum(f.stat().st_size for f in work.rglob('*')if f.is_file()and not f.is_symlink())
 shutil.rmtree(work);save('cleanup',dict(removed=not work.exists(),bytes=total))
