from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;e=r.parent/'evidence';e.mkdir(exist_ok=True);src=r.parent/'source';q=json.loads((r/'source.json').read_bytes())
git=lambda *a:sp.check_output(['git','-C',src,*a],text=True).strip()
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def save(k,j):(e/(k+'.json')).write_text(json.dumps(j,indent=2)+'\n')
w=Path(tempfile.mkdtemp())
try:
 assert git('rev-parse','HEAD')==q['parent']
 patch=w/'change.patch';patch.write_bytes(sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/candidate.patch']));assert sha(patch)==q['sha256']
 units='x86_apx_rex2 x86_evex_detail x86_vex_legacy_prefix x86_apx_evex_existing_gpr x86_legacy_address_size'.split()
 cf=os.environ['SCAN_PROFILE'];args={'gcc':['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],'clang':['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],'full':[]}[cf];profiles=['full','diet','noatt']
 receipts={}
 for profile in profiles:
  b=w/profile
  args_p={'full':[],'diet':['-DCAPSTONE_BUILD_DIET=ON'],'noatt':['-DCAPSTONE_X86_ATT_DISABLE=ON']}[profile]
  sp.run(['cmake','-S',src,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*args,*args_p],check=True)
  sp.run(['cmake','--build',b,'--target','capstone_static','--parallel','4'],check=True)
  lib,=[p for p in b.rglob('*')if p.name in ('capstone.lib','capstone_static.lib','libcapstone.a')]
  receipts[profile]=dict(archive=sha(lib),file=str(lib.relative_to(b)))
 git('apply','--index',patch);assert git('write-tree')==q['tree'] and len(git('diff','--cached','--name-only').splitlines())==4
 for profile in profiles:
  b=w/profile
  sp.run(['cmake','--build',b,'--target','capstone_static',*units,'--parallel','4'],check=True)
  args=['ctest','--test-dir',b,'--no-tests=error','--output-on-failure','--output-junit',e/(profile+'.xml'),'-R','^unit_('+'|'.join(units)+')$']
  sp.run(args,check=True);assert sha(b/receipts[profile]['file'])==receipts[profile]['archive']
 save('complete',dict(complete=True,source=q,profiles=receipts,units=units))
finally:
 n=sum(p.stat().st_size for p in w.rglob('*')if p.is_file()and not p.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

