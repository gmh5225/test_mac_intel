from pathlib import Path
import collections,hashlib,json,os,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;e=r.parent/'evidence';e.mkdir(exist_ok=True);s=r.parent/'source'
q=json.loads((r/'source.json').read_bytes());profile=os.environ['SCAN_PROFILE']
git=lambda *a:sp.check_output(['git','-C',s,*a],text=True).strip()
def run(*a):sp.run(a,check=True)
def save(name,v):(e/(name+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def sha(b):return hashlib.sha256(b).hexdigest()
w=Path(tempfile.mkdtemp());b=w/'build'
try:
 assert git('rev-parse','HEAD')==q['patch_base']
 blob=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/candidate.patch']);assert sha(blob)==q['sha256']
 worktree=(r/'candidate.patch').read_bytes()
 assert worktree.replace(b'\r\n',b'\n')==blob
 save('patch-input',dict(blob_sha256=sha(blob),checkout_sha256=sha(worktree),crlf_checkout=blob!=worktree,parent=git('rev-parse','HEAD')))
 arches=['X86','ARM','AARCH64','MIPS','PPC','RISCV']if profile not in('reduced','diet')else['X86','PPC']
 flags=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF',*['-DCAPSTONE_'+a+'_SUPPORT=ON'for a in arches],'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON']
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
 for tag in ('base','canonical','fixed'):
  if tag!='base':
   patchname='canonical' if tag=='canonical' else 'candidate'
   rec=json.loads((r/'canonical.json').read_text()) if tag=='canonical' else q
   patch=w/(patchname+'.patch');raw=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+patch.name]);patch.write_bytes(raw)
   assert sha(raw)==rec['sha256'] and rec['patch_base']==q['patch_base'] and rec['parent']==(q['patch_base'] if tag=='canonical' else json.loads((r/'canonical.json').read_bytes())['commit'])
   git('restore','--source='+q['patch_base'],'--staged','--worktree','--','.')
   git('apply','--index',patch);assert git('write-tree')==rec['tree']
   if 'x86_vex_ifma' not in units:units.append('x86_vex_ifma')
  run(os.sys.executable,'-B',s/'suite/synctools/x86_mapping_counts.py','--check')
  run('cmake','--build',b,'--target','capstone_static','capstone_shared',*units,'--parallel','4')
  result=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],text=True,capture_output=True);(e/(tag+'-ctest.txt')).write_text(result.stdout+result.stderr)
  if result.returncode:print(result.stdout+result.stderr,flush=True);result.check_returncode()
  ns='1' if profile in ('noatt','diet') else '2'
  links={}
  for typ in ('static','shared'):
   for driver in (('branches','secondary') if tag=='base' else ('branches','secondary','ifma')):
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
     assert len(stats)==3 and 0<stats[1]<stats[0] and stats[2],(profile,typ,route,stats)
     assert driver=='secondary' or stats[1]>20000
     links[typ+"/"+driver][route]=stats
  if active:
   run('cmake','--build',active_build,'--target','capstone_static',*units,'--parallel','4')
   commands=json.loads((active_build/'compile_commands.json').read_bytes())
   assert {'X86VectorFallback64.c','X86MemoryFallback32.c'} <= {Path(v['file']).name for v in commands}
   import re,shlex
   rows_att=[z for z in commands if Path(z['file']).name=='X86ATTInstPrinter.c']
   assert len(rows_att)==1
   command=shlex.split(rows_att[0]['command']);command=command[:command.index('-o')]
   assert ('-DX86_ATT_VECTOR_REGISTER_NAMES' in command)==(tag=='fixed' and os.uname().machine=='x86_64'),command
   if tag=='fixed':
    names=(s/'arch/X86/X86GenRegisterName.inc').read_text()
    (w/'original-att-register-names.inc').write_text(names)
    total=sum(bool(v.strip())for v in re.search(r'RegAsmOffset\[\]\s*=\s*\{([^}]+)\}',names)[1].split(','))
    driver=r/'register-stream.c';exe=w/'stream';archive=active_build/'libcapstone.a'
    run(*command,'-I',s,'-I',w,'-DLEGACY_REGS='+str(total),driver,archive,'-o',exe)
    streams=json.loads(sp.check_output([exe],text=True));assert streams['names']==340 and streams['states']==11206400 and streams['callbacks']==4169760
    save('vector-stream',streams)
   result=sp.run(['ctest','--test-dir',active_build,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],capture_output=True,text=True)
   (e/(tag+'-static-ctest.txt')).write_text(result.stdout+result.stderr)
   if result.returncode:print(result.stdout+result.stderr,flush=True);result.check_returncode()
   active_rows[tag]={}
   for driver in ('branches','secondary'):
    exe=w/('active-'+driver);lib=active_build/'libcapstone.a'
    run('clang','-std=c11','-O2','-DTEST_PRIVATE','-I',s/'include',r/(driver+'.c'),lib,'-o',exe)
    observed={route:list(map(int,sp.check_output([exe,ns,str(i)]).split()))for i,route in enumerate(('public','fixed'))}
    assert observed==links['static/'+driver]
    active_rows[tag][driver]=observed
  rows[tag]=links;save('results',rows)
 assert rows['base']==rows['fixed']==rows['canonical']
 save('complete',dict(complete=True,source=q,profile=profile,units=units,rows=rows,architectures=arches,active_rows=active_rows))
finally:
 n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

