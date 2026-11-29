from pathlib import Path
import struct,re,platform,collections,hashlib,json,os,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;e=r.parent/'evidence';e.mkdir(exist_ok=True);s=r.parent/'source'
q=json.loads((r/'source.json').read_bytes());profile=os.environ['SCAN_PROFILE']
git=lambda *a:sp.check_output(['git','-C',s,*a],text=True).strip()
def run(*a):sp.run(a,check=True)
def save(name,v):(e/(name+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def sha(b):return hashlib.sha256(b).hexdigest()
w=Path(tempfile.mkdtemp());b=w/'build'
try:
 assert git('rev-parse','HEAD')==q['checkout']
 def patch(tag):
  row=q['stages'][tag];path=w/(tag+'.patch')
  raw=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+path.name])
  assert sha(raw)==row['sha256'];path.write_bytes(raw);git('apply','--index',path);assert git('write-tree')==row['tree']
 arches=['X86','ARM','AARCH64','MIPS','PPC','RISCV']if profile not in('reduced','diet')else['X86','PPC']
 flags=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF',*['-DCAPSTONE_'+a+'_SUPPORT=ON'for a in arches],'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON']
 flags+=dict(gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],full=[],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],reduced=['-DCAPSTONE_X86_REDUCE=ON'])[profile]
 run('cmake','-G','Ninja','-S',s,'-B',b,*flags);units=['x86_reg_access','x86_mapping_counts','x86_buffer_bounds','text_option']
 if profile not in('diet','reduced'):units+=['x86_simple_output','x86_evex_detail','x86_vex_legacy_prefix']
 if len(arches)>2:units+=['arm_reg_access','aarch64_scan','mips_scan','riscv_reg_access']
 # The production selector exists only in static six-backend Linux Clang 18 Release.
 # Build the OBJECT and static clients there as well as the ordinary shared recipes.
 active_build=w/'active'
 active=profile=='clang' and os.sys.platform=='linux'
 active_rows={}
 if active:run('cmake','-G','Ninja','-S',s,'-B',active_build,*flags,'-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
 rows={};hashes={}
 units.append('x86_vex_ifma')
 objects={}
 def selected(build,tag,enabled):
  commands=json.loads((build/'compile_commands.json').read_bytes())
  found={Path(z['file']).name for z in commands if 'X86_ATT_PRINT_WORDS' in z['command']}
  activated=enabled and platform.machine().lower()in('x86_64','amd64')
  assert found==({'X86ATTInstPrinter.c'} if activated and tag!='corrected'else set()),(tag,enabled,found)
  if os.sys.platform=='linux':
   scope='static' if enabled else 'joint'
   objects.setdefault(scope,{})[tag]={str(f.relative_to(build)):sha(f.read_bytes())for f in build.rglob('*.c.o')if any(k in str(f)for k in ('CMakeFiles/capstone.dir/','CMakeFiles/capstone_x86_native.dir/','CMakeFiles/capstone_x86_iter32.dir/','CMakeFiles/capstone_x86_iter64.dir/'))}
 assert profile=='reduced'
 for tag in ('corrected','wide','vex3','words','aligned'):
  git('restore','--source=HEAD','--staged','--worktree','--','.')
  patch('corrected')
  if tag!='corrected':patch(tag)
  run(os.sys.executable,'-B',s/'suite/synctools/x86_mapping_counts.py','--check')
  run(os.sys.executable,'-B',s/'suite/synctools/x86_mnemonic_sizes.py','--check')
  if tag in ('words','aligned'):
   words=[int(v,16)for v in re.findall(r'UINT64_C\(0x([0-9a-fA-F]+)\)',(s/'arch/X86/X86GenATTPrintWords.inc').read_text())]
   assert len(words)==q['entries'] and sha(b''.join(struct.pack('<Q',v) for v in words))==q['storage_sha256']

  run('cmake','--build',b,'--target','capstone_static','capstone_shared',*units,'--parallel','4')
  result=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],text=True,capture_output=True);(e/(tag+'-ctest.txt')).write_text(result.stdout+result.stderr)
  if result.returncode:print(result.stdout+result.stderr,flush=True);result.check_returncode()
  selected(b,tag,False)
  ns='1' if profile in ('noatt','diet') else '2'
  links={}
  for typ in ('static','shared'):
   for driver in ('branches','secondary','vexmem','ifma'):
    src=(s/'tests/unit/x86_vex_ifma.c') if driver=='ifma' else (r/(driver+'.c'))
    win=os.name=='nt';exe=(b if win and typ=='shared'else w)/(f'{tag}-{typ}-{driver}.exe' if win else 'check')
    if win:
     runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON'in(b/'CMakeCache.txt').read_text() else '/MD'
     lib=b/('capstone_static.lib'if typ=='static'else'capstone.lib')
     run('cl','/nologo','/std:c11','/O2',runtime,*(['/DTEST_PRIVATE'] if typ=='static' else []),'/I'+str(s/'include'),src,lib,'/Fo:'+str(w/'driver.obj'),'/Fe:'+str(exe))
    else:
     lib=b/('libcapstone.a'if typ=='static'else ('libcapstone.dylib'if os.sys.platform=='darwin'else 'libcapstone.so'))
     run('gcc' if profile=='gcc'else 'clang','-std=c11','-O2',*(['-DTEST_PRIVATE'] if typ=='static' else []),'-I',s/'include',src,lib,'-Wl,-rpath,'+str(b),'-o',exe)
    if driver=='ifma':
     run(exe);continue
    links[typ+"/"+driver]={}
    for route in (('public','fixed') if typ=='static' else ('public',)):
     stats=list(map(int,sp.check_output([exe,ns,str(int(route=='fixed'))]).split()))
     assert len(stats)==3 and stats[0]>0 and stats[2]
     if driver=='vexmem':
      assert stats[0]==250880 and stats[1]==0,(profile,typ,route,stats)
     else:
      assert 0<stats[1]<stats[0],(profile,typ,route,stats)
     assert driver not in ('branches',) or stats[1]>20000
     links[typ+"/"+driver][route]=stats
  if active:
   run('cmake','--build',active_build,'--target','capstone_static',*units,'--parallel','4')
   selected(active_build,tag,True)
   commands=json.loads((active_build/'compile_commands.json').read_bytes())
   assert {'X86VectorFallback64.c','X86MemoryFallback32.c'} <= {Path(v['file']).name for v in commands}
   result=sp.run(['ctest','--test-dir',active_build,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],capture_output=True,text=True)
   (e/(tag+'-static-ctest.txt')).write_text(result.stdout+result.stderr)
   if result.returncode:print(result.stdout+result.stderr,flush=True);result.check_returncode()
   active_rows[tag]={}
   for driver in ('branches','secondary','vexmem'):
    exe=w/('active-'+driver);lib=active_build/'libcapstone.a'
    run('clang','-std=c11','-O2','-DTEST_PRIVATE','-I',s/'include',r/(driver+'.c'),lib,'-o',exe)
    observed={route:list(map(int,sp.check_output([exe,ns,str(i)]).split()))for i,route in enumerate(('public','fixed'))}
    assert observed==links['static/'+driver]
    active_rows[tag][driver]=observed
  rows[tag]=links;save('results',rows)
 assert all(row==rows['corrected']for row in rows.values())
 for scope,groups in objects.items():
  a,b,c=[groups[t]for t in ('corrected','words','aligned')]
  assert len(a)>45 and set(a)==set(b) and set(a)<=set(c)
  assert a.keys()==b.keys()==c.keys()
  if scope=='joint' or platform.machine().lower()not in('x86_64','amd64'):assert a==b==c
  else:
   for u,v in ((a,b),(b,c),(a,c)):assert [Path(k).name for k in u if u[k]!=v[k]]==['X86ATTInstPrinter.c.o']
 save('complete',dict(complete=True,source=q,profile=profile,units=units,rows=rows,architectures=arches,active_rows=active_rows,objects=objects))
finally:
 n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

