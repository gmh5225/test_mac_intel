"""Native non-benchmark validation. No target executable or build product is uploaded."""
from pathlib import Path
import os,sys,shutil,tempfile,platform,hashlib,subprocess as sp,json,re,xml.etree.ElementTree as ET
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
def save(k,v):(ev/(k+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def sha(x):return hashlib.sha256(x).hexdigest()
def run(*args):sp.run(args,check=True)
def get(*args):return sp.check_output(args,text=True).strip()
manifest=json.loads((r/'source.json').read_bytes());profile=os.environ['SCAN_PROFILE']
config=manifest['ports'][profile]
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
assert sha(Path(__file__).read_text(encoding='utf-8').encode())==manifest['runner']
assert (sys.platform,platform.machine().lower())==(config['system'],config['arch'])
versions={}
for tag,node in manifest['stages'].items():
 data=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
 assert sha(data)==node['sha256']and get('git','-C',src,'write-tree')==node['from_tree']
 sp.run(['git','-C',src,'apply','--cached','--whitespace=error','-'],input=data,check=True)
 assert get('git','-C',src,'write-tree')==node['tree']
 versions[tag]=node['tree']
assert node['commit']==manifest['entry']
w=Path(tempfile.mkdtemp(prefix='csport-'))
try:
 # Trust LF from the Git objects on every host. The CI checkout is disposable.
 clean=w/'tree';clean.mkdir()
 run('git','-C',src,'-c','core.autocrlf=false','checkout-index','--all','--prefix='+clean.as_posix()+'/')
 for k,v in manifest['units'].items():assert sha((clean/k).read_bytes())==v
 assert not (clean/'.git').exists()
 flags=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DPython3_EXECUTABLE='+sys.executable]
 flags+=['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('X86','ARM','AARCH64','MIPS','PPC','RISCV')]
 flags+=config['options']
 build=w/'out';xml=ev/'unit.xml'
 run('cmake','-S',clean,'-B',build,'-G','Ninja',*flags)
 cache=(build/'CMakeCache.txt').read_text()
 assert 'CMAKE_BUILD_TYPE:STRING=Release' in cache and 'CAPSTONE_BUILD_CSTEST:BOOL=ON' in cache
 compiler,=build.glob('CMakeFiles/*/CMakeCCompiler.cmake')
 stamp=compiler.read_text()
 def cm(k):return re.search('set\\(CMAKE_C_COMPILER_'+k+' "([^"]+)"',stamp)[1]
 assert cm('ID')==config['compiler']
 entries=json.loads((build/'compile_commands.json').read_bytes())
 compiled={Path(e['file']).name:e['command'] for e in entries}
 sources=['X86Mapping.c','AArch64Mapping.c','PPCMapping.c']
 assert all(k in compiled for k in sources)
 for k in sources:
  assert ('CAPSTONE_DIET'in compiled[k])==profile.endswith('diet')
  assert 'CAPSTONE_AARCH64_DETAIL_LAYOUT'not in compiled[k]and 'CAPSTONE_PPC_DETAIL_SLOT_LAYOUT'not in compiled[k]
 info=dict(profile=profile,system=platform.system(),arch=platform.machine(),host=config,tree=node['tree'],compiler=[cm('ID'),cm('VERSION')],cmake=get('cmake','--version').splitlines()[0],flags=flags)
 save('config',info)
 run('cmake','--build',build,'--config','Release','--parallel','4','--target','capstone_static',*config['targets'])
 run('ctest','--test-dir',build,'-C','Release','--no-tests=error','--output-on-failure','--parallel','3','--output-junit',xml,'-R','^unit_('+'|'.join(config['cases'])+')$')
 rows=ET.parse(xml).findall('.//testcase')
 names=sorted(z.attrib['name']for z in rows)
 assert names==sorted('unit_'+k for k in config['cases']) and not any(z.find(k)is not None for z in rows for k in ('skipped','error','failure'))
 save('complete',dict(complete=True,source=manifest,config=info,versions=versions,results=names,xml=sha(xml.read_bytes())))
finally:
 size=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink())
 shutil.rmtree(w)
 save('cleanup',dict(removed=not w.exists(),bytes=size))
