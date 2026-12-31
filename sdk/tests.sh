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
# All original labels and XML verdicts above remain authoritative.
if test "$1" = semantic && test -f "$ev/related.xml"; then
  export CC=clang-18 CXX=clang++-18 CMAKE_BUILD_PARALLEL_LEVEL=4
  python3 - "$ev" >"$ev/diagnostic209.log" 2>&1 <<'PY'
"""Investigate one LLVM assertion only after the unchanged SDK suites.
Run the original targeted test, exercise two valid and two invalid return
routes in the test's scratch module, restore the sources and original target.
Do not alter the library or the pre-diagnostic XML, receipts or exit status."""
import os,sys,json,hashlib,subprocess as sp,re,xml.etree.ElementTree as et
from pathlib import Path
path='unittests/lift/format/MachOPointerRelocationBoundaryTests.cpp'
target='NeverDMachOPointerRelocationBoundaryTests'
case='LLVMCodePointerInvariantBoundary.PreservesExactCodeIdentityAcrossAdjustedRecurrentPhiAcrossFormats'
def sha(x):return hashlib.sha256(x).hexdigest()
def git(*a):return sp.check_output(['git',*a],text=True).strip()
def once(text,old,new):
 assert text.count(old)==1,(old,text.count(old))
 return text.replace(old,new)
def corrected(s):
 i=s.index('        bool ReturnLoadsExitPhi = false;')
 j=s.index('        EXPECT_TRUE(ReturnLoadsExitPhi);',i)+len('        EXPECT_TRUE(ReturnLoadsExitPhi);')
 assert s.count('ReturnLoadsExitPhi')==3
 return s[:i]+'''        // A full-width return copy can be forwarded to the original join.
        // Otherwise every write to the returned slot must copy that same
        // exit value, not the loop's current value or the exact initializer.
        ASSERT_TRUE(ReturnLoad->isSimple());
        const auto *ReturnSlot =
            ReturnLoad->getPointerOperand()->stripPointerCasts();
        if (ReturnSlot == ExitPhiSlot)
          continue;

        bool SawReturnCopy = false;
        for (const llvm::StoreInst *Store : Stores) {
          if (Store->getPointerOperand()->stripPointerCasts() != ReturnSlot)
            continue;
          const auto *SourceLoad =
              llvm::dyn_cast<llvm::LoadInst>(Store->getValueOperand());
          ASSERT_TRUE(Store->isSimple());
          ASSERT_NE(SourceLoad, nullptr);
          EXPECT_TRUE(SourceLoad->isSimple());
          EXPECT_EQ(SourceLoad->getPointerOperand()->stripPointerCasts(),
                    ExitPhiSlot);
          SawReturnCopy = true;
        }
        EXPECT_TRUE(SawReturnCopy);'''+s[j:]
def instrument(new):
 s=once(new,'#include "llvm/IR/Verifier.h"','#include "llvm/IR/Verifier.h"\n#include "llvm/IR/IRBuilder.h"\n#include <cstdlib>')
 a=s.index('     '+case.split('.')[1]+') {')
 key='        llvm::Value *ReturnValue = ObservedReturn->getReturnValue();'
 i=s.index(key,a)
 # Keep mutation outside the synthesizer and under test-only control.
 # Only the terminal return and (optionally) a test-created copy are changed.
 s=s[:i]+'''        if (const char *Route = std::getenv("CHECK_RETURN_209")) {
          auto *Term = const_cast<llvm::ReturnInst *>(ObservedReturn);
          llvm::IRBuilder<> Edit(Term);
          llvm::Value *V = Term->getReturnValue();
          if (Route[0] == 'x') {
            ASSERT_NE(CurrentPhiLoad, nullptr);
            V = Edit.CreateLoad(V->getType(), const_cast<llvm::Value *>(CurrentPhiLoad->getPointerOperand()));
          }
          if (Route[1] == 'c') {
            auto *Slot = Edit.CreateAlloca(V->getType());
            Stores.push_back(Edit.CreateStore(V, Slot));
            V = Edit.CreateLoad(V->getType(), Slot);
          }
          Term->setOperand(0, V);
          expectValidModule(*Module);
        }
'''+s[i:]
 return once(s,'        if (ReturnSlot == ExitPhiSlot)','''        llvm::errs() << "CHECK209 direct=" << unsigned(ReturnSlot == ExitPhiSlot)
                     << " current=" << unsigned(ReturnSlot == CurrentPhiSlot) << "\\n";
        if (std::getenv("PRINT_RETURN_209"))
          EmittedCaller->print(llvm::errs());
        if (ReturnSlot == ExitPhiSlot)''')
def experiment(dev,src_hash,fixed_hash,ev):
 b=Path('build-sdk')
 binary=(b/'bin'/target).resolve()
 src=Path(path)
 assert src.is_file() and not src.is_symlink()
 original=src.read_text()
 assert sha(original.encode())==src_hash
 new=corrected(original)
 assert sha(new.encode())==fixed_hash
 assert git('rev-parse','HEAD')==dev
 assert git('write-tree')==(ev/'neverd.txt').read_text().strip()
 assert git('-C','third_party/capstone','write-tree')==(ev/'tree.txt').read_text().strip()
 tab=et.parse(ev/'related.xml').getroot()
 rows=[x for x in tab.findall('testcase') if x.get('name')==case]
 assert len(rows)==1 and rows[0].find('skipped')is None
 expected=rows[0].find('failure')is not None
 print('accepted original before diagnostic',not expected,flush=True)
 assert 'CHECK_RETURN_209' not in os.environ and 'PRINT_RETURN_209' not in os.environ
 actions={}
 def verify():
  sp.run(['sha256sum','--check',ev/'libraries.txt'],check=True)
  assert git('write-tree')==(ev/'neverd.txt').read_text().strip()
  assert git('-C','third_party/capstone','write-tree')==(ev/'tree.txt').read_text().strip()
 def run(label,route='',dump=False):
  verify()
  env=os.environ.copy()
  if route:env['CHECK_RETURN_209']=route
  if dump:env['PRINT_RETURN_209']='1'
  p=sp.run([binary,'--gtest_color=no','--gtest_filter='+case],text=True,stdout=sp.PIPE,stderr=sp.STDOUT,env=env,timeout=120)
  assert p.returncode in (0,1) and p.stdout.count('[ RUN      ] '+case)==1
  drop=p.stdout.count(': Failure')
  counts={k:p.stdout.count('CHECK209 direct='+k[0]+' current='+k[1])for k in ('10','00','01')}
  print('trial',label,p.returncode,'failures',drop,counts,p.stdout[:2000],flush=True)
  actions[label]=dict(failed=p.returncode,assertions=drop,slot=counts,sha=sha(binary.read_bytes()),src=sha(src.read_bytes()))
  (ev/'diagnostic209.json').write_text(json.dumps(actions,indent=2)+'\n')
  if dump:(ev/'return209.log').write_text(p.stdout)
  return p.returncode,counts,drop
 def build(data):
  src.write_text(data)
  sp.run([sys.executable,'scripts/build.py','build-sdk','--config','Release','--target',target,'--parallel','4'],check=True,timeout=700)
  assert src.read_text()==data
 original_run=run('original')
 assert original_run[0]==int(expected)
 try:
  build(instrument(new))
  actual=run('emitted',dump=True)
  copied=run('copy','oc')
  wrong=run('wrong','xd')
  indirect=run('wrongCopy','xc')
  assert actual[0]==0 and actual[1]['10']==12
  assert copied[0]==0 and copied[1]['00']==12
  assert wrong[0]==1 and wrong[1]['01']>=1 and wrong[2]>=1
  assert indirect[0]==1 and indirect[1]['00']==12 and indirect[2]==12
  build(new)
  assert run('onlyPatch')[0]==0
  p=sp.run(['ctest','--test-dir','build-sdk','--build-config','Release','-L','^'+target+'$','--no-tests=error','--parallel','4','--output-on-failure','--output-junit',ev/'focused209.xml'],stdout=sp.PIPE,stderr=sp.STDOUT,timeout=900,text=True)
  print('focused',p.returncode,p.stdout[-1300:],flush=True)
  assert p.returncode==0
 finally:
  build(original)
  assert run('restored')[0]==int(expected)
  assert not git('diff','--name-only','--',path)
  print('original test restored; unmodified verdicts retained',flush=True)

experiment(*('f1d512daf090e9307a5a1925d530344c5b167333', '04dce47214f3ca91e6ae08617bf77d81d2c41e2f832b1a29d115d0de6ce44cdc', '38e8e858823f2b20dd9e704e711be1ab179fa9d9d199bb276a462d0abb416bfc'),Path(sys.argv[1]))
PY
fi
exit "$rc"
