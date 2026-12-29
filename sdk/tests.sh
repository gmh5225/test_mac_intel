#!/usr/bin/env bash
set -euo pipefail
root=$PWD
ev=$root/evidence
cd nd
ulimit -c 0
sha256sum --check "$ev/libraries.txt"
export NEVERD_CEF_REDIST_12027_X64="$RUNNER_TEMP/cef.redist.x64.120.2.7.nupkg" NEVERD_REQUIRE_CEF_RESOURCE_CORPUS=1
test -s "$NEVERD_CEF_REDIST_12027_X64"
case "$1" in
  api)
    labels="^($(paste -sd'|' "$root/sdk/targets.txt")|NeverDPythonSDKUnitTests|NeverDBytePatchPythonIntegration|NeverDTranslationPythonIntegration|NeverDConcolicPythonIntegration|NeverDSimplifySurfaceAgreement)$"
    ;;
  semantic) labels='^NeverDSemanticTests$';;
  *) exit 2;;
esac
ctest --test-dir build-sdk -C Release -L "$labels" --no-tests=error --show-only=json-v1 >"$RUNNER_TEMP/$1.json"
python3 - "$RUNNER_TEMP/$1.json" "$root/sdk/targets.txt" "$1" "$ev/$1-counts.json" <<'PY'
import sys,collections,json
tests=json.load(open(sys.argv[1]))['tests']
labels=collections.Counter(x for t in tests for p in t['properties'] if p['name']=='LABELS' for x in p['value'])
json.dump(labels,open(sys.argv[4],'w'),sort_keys=True)
print('discovered',len(tests),labels.most_common(6))
if sys.argv[3]=='api':
  required=set(open(sys.argv[2]).read().split()+['NeverDPythonSDKUnitTests','NeverDBytePatchPythonIntegration','NeverDTranslationPythonIntegration','NeverDConcolicPythonIntegration','NeverDSimplifySurfaceAgreement'])
  assert not required-set(labels),required-set(labels)
  assert len(tests)>850
else:assert len(tests)>15000
PY
rc=0
ctest --test-dir build-sdk -C Release -L "$labels" --no-tests=error --output-on-failure --parallel 4 --output-junit "$ev/$1.xml" >"$ev/$1.log" 2>&1 || rc=$?
grep -E 'tests passed|Total Test time|\*\*\*Failed|\*\*\*Timeout' "$ev/$1.log" | cut -c1-192 | tail -25 || :
python3 - "$ev/$1.xml" "$1" <<'PY' || rc=7
import sys,xml.etree.ElementTree as et
s=et.parse(sys.argv[1]).getroot()
print(s.attrib)
passed=[t.get('name') for t in s.iter('testcase') if all(t.find(n) is None for n in ('failure','error','skipped'))]
if sys.argv[2]=='api':
  for q in ('PinnedCEF12027','OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting','RestrictedLLVMCPrintsANativeRegistrationFrame'):
    assert any(q in t for t in passed),q
PY
if test "$1" = api;then
  case_name=BinaryDiffSDK.OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting
  build-sdk/bin/NeverDBinaryDiffSDKTests --gtest_color=no --gtest_filter="$case_name" --gtest_repeat=256 >"$ev/lifts.log" 2>&1
  test "$(grep -Fc "[       OK ] $case_name " "$ev/lifts.log")" = 256
  ctest --test-dir build-sdk -C Release -L '^NeverDBinaryDiffSDKTests$' -R '(FunctionDetailCancellationCacheAndRefreshKeepState|ChangeObservationStopRefreshAndDeadlineShareOneJob|CallEffectInspectionCanCancelCacheAndRefresh|OwnedScalarQueryCanCancelTimeOutAndRetryFreshLifting)' --repeat until-fail:10 --no-tests=error --output-on-failure --parallel 3 >"$ev/stress.log" 2>&1
  test "$(grep -c 'BinaryDiffSDK\..*Passed' "$ev/stress.log")" = 40
  tail -6 "$ev/stress.log"
fi
sha256sum --check "$ev/libraries.txt"
if test "$1" = semantic; then
  ctest --test-dir build-sdk -C Release -L '^(NeverDMachOPointerRelocationBoundaryTests|NeverDLLVMCFrameMemoryTests|NeverDJumpTableTests)$' --no-tests=error --parallel 4 --output-on-failure --output-junit "$ev/related.xml" >"$ev/related.log" 2>&1 || rc=12
  python3 - "$ev/related.xml" <<'PY'
import sys,xml.etree.ElementTree as et
s=et.parse(sys.argv[1]).getroot()
print(s.attrib)
assert int(s.get('tests'))>=1200
for group in ('LLVMFrameSlotProof.', 'LLVMCFrameMemory.'):
    assert any(group in t.get('name') and not list(t.iter('skipped')) for t in s.iter('testcase')),group
assert any('ReachingStoreIterationsReuseOnlyIdenticalFootprints' in t.get('name') and not list(t.iter('skipped')) for t in s.iter('testcase'))
PY
fi
# After all suites, keep the original status and isolate inherited failures.
if test "$1" = semantic && ((rc!=0)); then
  export CC=clang-18 CXX=clang++-18 CMAKE_BUILD_PARALLEL_LEVEL=4
  python3 - "$ev" >"$ev/isolation147.log" 2>&1 <<'PY'
"""Only diagnose failures already seen on unmodified dev AFTER all suites
on the normal binaries. These pass ablations cannot turn a red result green."""
import os,sys,hashlib,json,re,subprocess as sp,xml.etree.ElementTree as et
from pathlib import Path
def sha(x):return hashlib.sha256(x).hexdigest()
def git(*a):return sp.check_output(['git',*a],text=True).strip()
def errors(file):
 root=et.parse(file).getroot()
 assert len(root.findall('testcase'))==int(root.get('tests'))
 return [v.get('name').split('  #')[0] for v in root.findall('testcase')if v.find('failure')is not None]
flags='lib/ir/med/flags/MedFlags.cpp'
select='lib/ir/med/pass/MedDominatedSelects.cpp'
lower='lib/ir/med/lower/LowToMed.cpp'
def versions(key,src):
 dst=src.copy()
 def swap(name,k,v):
  assert dst[name].count(k)==1
  dst[name]=dst[name].replace(k,v)
 if key in ('flags','both'):
  swap(flags,'  foldFlagConditions(Func);','  // Diagnostic: omit cross-block flag fold.')
 if key in ('selects','both'):
  swap(lower,'    const bool Decided = foldDominatedSelects(Func);','    const bool Decided = false;')
 if key=='predicate':
  swap(select,'  if (HasARMRegisterSelect)\n    Changed |= Fold.foldPredicatedInputs();','  (void)HasARMRegisterSelect;')
 if key=='decided':
  swap(select,'  bool Changed = Fold.foldDecided();','  bool Changed = false;')
 if key=='branch':
  swap(select,'  if (HasBranch)\n    Changed |= Fold.run();','  (void)HasBranch;')
 return dst
initial=['flags','selects','both']
extra=['predicate','decided','branch']
def experiment(dev,hashes,known,d):
 assert Path.cwd().name=='nd' and git('rev-parse','HEAD')==dev
 assert not git('diff','--name-only','--',flags,select,lower)
 src={name:Path(name).read_text()for name in (flags,select,lower)}
 assert {k:sha(v.encode())for k,v in src.items()}==hashes
 names=sorted(set(known)&set(errors(d/'semantic.xml')))
 if not names:return
 assert all(re.fullmatch(r'[\w./]+',n)for n in names)
 binary=Path('build-sdk/bin/NeverDSemanticTests').resolve()
 cap=Path('build-sdk/third_party/capstone/libcapstone.a')
 sig=(d/'libraries.txt').read_text()
 results={}
 def verify():
  assert git('write-tree')==(d/'neverd.txt').read_text().strip()
  assert git('-C','third_party/capstone','write-tree')==(d/'tree.txt').read_text().strip()
  assert sha(cap.read_bytes())+'  '+str(cap) in sig
 def run(key):
  verify()
  p=sp.run([binary,'--gtest_color=no','--gtest_also_run_disabled_tests','--gtest_filter='+':'.join(names)],cwd='build-sdk/unittests/semantic',stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=320)
  print('diagnostic',key,p.returncode,p.stdout[-12000:],flush=True)
  assert p.returncode in (0,1)
  assert sorted(re.findall(r'^\[ RUN +\] ([\w./]+)',p.stdout,re.M))==names
  bad=[v for v in names if not re.search(r'^\[ +OK +\] '+re.escape(v)+r'(?:\s|$)',p.stdout,re.M)]
  assert bool(p.returncode)==bool(bad)
  results[key]=dict(failed=bad,passed=sorted(set(names)-set(bad)),elf=sha(binary.read_bytes()))
  (d/'isolation147.json').write_text(json.dumps(results,indent=2,sort_keys=True)+'\n')
  return bad
 def build(key):
  for name,v in versions(key,src).items():
   if Path(name).read_text()!=v:Path(name).write_text(v)
  sp.run([sys.executable,'scripts/build.py','build-sdk','--config','Release','--target','NeverDSemanticTests','--parallel','4'],check=True,timeout=1500)
  return run(key)
 original=run('original')
 jobs=initial.copy()
 try:
  for key in jobs:
   bad=build(key)
   if key=='selects' and set(original)-set(bad):jobs.extend(extra)
 finally:
  build('restored')
  assert not git('diff','--name-only','--',flags,select,lower)
  print('Restored scratch sources. All acceptance counts refer to the original build only.')
experiment(*('67040ea1fc79c4613f1767662c03118dc5eef810', {'lib/ir/med/flags/MedFlags.cpp': 'af25c3a2e93a299fbae267bca825efe935b35c4f8c1ef9cdcc63f9391da1794e', 'lib/ir/med/pass/MedDominatedSelects.cpp': '2a7f4d99f881cfc84966b565d71862b0fa43e9b16c7e1016840abc1ae82c36e8', 'lib/ir/med/lower/LowToMed.cpp': '630b2cdbe85dbeae6818ae4c73f26bb61a59b7692384fee29260bbad2465090f'}, ['FPCall/ARM32FPCallAbiRT.Verify/armfpc_ff', 'FPCmpHash/ARM32FPCmpHashRT.Verify/armfch_branch', 'FPConv/ARM32FPConvEdgeRT.Verify/armfpc_fcmp', 'FPConvLLVMC/ARM32FPConvEdgeLLVMCRT.Verify/armfpc_fcmp', 'OptStress116/ARM32OptStress116RT.Verify/armo116_bres', 'OptStress138/ARM32OptStress138RT.Verify/armo138_bres', 'OptStress190/ARM32OptStress190RT.Verify/armo190_prim', 'OptStress226/ARM32OptStress226RT.Verify/armo226_cmpsel', 'OptStress58/ARM32OptStress58RT.Verify/armo58_dijkstra', 'OptStress69/ARM32OptStress69RT.Verify/armo69_f32acc', 'CarryChain/ARM32CarryChainRT.Verify/armcc_ovfadd', 'BsrParamReg/X86BsrParamRegRT.Verify/clz_ternary_preserve']),Path(sys.argv[1]))
PY
fi
exit "$rc"
