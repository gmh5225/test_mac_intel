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
  python3 - "$ev" >"$ev/isolation174.log" 2>&1 <<'PY'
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
dce="lib/ir/med/pass/MedDCE.cpp"
flags='lib/ir/med/flags/MedFlags.cpp'
select='lib/ir/med/pass/MedDominatedSelects.cpp'
lower='lib/ir/med/lower/LowToMed.cpp'
def versions(key,src):
 dst=src.copy()
 def swap(name,k,v):
  assert dst[name].count(k)==1
  dst[name]=dst[name].replace(k,v)
 if key in ('selects','retselect'):
  swap(lower,'    const bool Decided = foldDominatedSelects(Func);','    const bool Decided = false;')
 if key=='pair':
  swap(select,'  if (HasARMRegisterSelect)\n    Changed |= Fold.foldPredicatedInputs();','  (void)HasARMRegisterSelect;')
 if key=='pair':
  swap(select,'  bool Changed = Fold.foldDecided();','  bool Changed = false;')
 if key=='dce':
  swap(lower,'    if (Decided) {\n      runDce(Func);','    if (Decided) {')
 if key=='phi':
  swap(lower,'    if (foldUnobservedPhiArms(Func))','    if (false)')
 if key in ('return','retselect'):
  for old,new in [('      }\n    }\n  };\n\n  // Whether \\p Op writes all of the register of \\p V, or calls a function that\n  // may leave another value there.\n  std::optional<llvm::DenseSet<std::pair<uint32_t, uint64_t>>> ClobberedAt;\n  const auto Replaces = [&](const MedOp &Op, const MedVar &V) {\n    if (Op.Output.Kind == MedVar::Reg && Op.Output.RegOff == V.RegOff &&\n        Op.Output.Size >= V.Size)\n      return true;\n    if (!Op.CallSiteId)\n      return false;\n    if (!ClobberedAt) {\n      ClobberedAt.emplace();\n      for (const MedCallClobber &Clobber : Func.CallClobbers)\n        if (Clobber.Value.Kind == MedVar::Reg && !Clobber.PreservedPrefixSize)\n          ClobberedAt->insert({Clobber.CallSiteId, Clobber.Value.RegOff});\n    }\n    return ClobberedAt->contains({Op.CallSiteId, V.RegOff});\n  };\n\n  // A nonlocal finally exit consumes the restored parent SP through the\n  // runtime, even when no ordinary SSA use survives. Keep the exact source\n  // definition and its dependencies for the later native contract check.\n  if (const auto Exits = getRegistrationSEHParentExits(Func))\n', '      }\n    }\n  };\n\n  // A nonlocal finally exit consumes the restored parent SP through the\n  // runtime, even when no ordinary SSA use survives. Keep the exact source\n  // definition and its dependencies for the later native contract check.\n  if (const auto Exits = getRegistrationSEHParentExits(Func))\n'), ('      for (uint64_t R : TRI.IntReturnRegs)\n        seedReg(R);\n    }\n\n    // What a predecessor leaves in a return register comes back from here\n    // too, unless every way on from there writes all of it first: `movss\n    // xmm0, [rdi]; ucomiss xmm0, xmm1; je` may skip an `addss xmm0, xmm2;\n    // ret` and return what it loaded.  Each register counts on its own:\n    // `movs r0, #5; movs r1, #6; ...; bxne lr` returns the five, and no ARM\n    // return names it.\n    const auto ReplacedAfter = [&](const MedBlock &Pred, const MedVar &V) {\n      llvm::SmallVector<const MedBlock *, 8> Open{&Pred};\n      llvm::SmallDenseSet<int, 8> Seen;\n      while (!Open.empty()) {\n        const MedBlock &From = *Open.pop_back_val();\n        if (!From.ExceptionalSuccs.empty())\n          return false;\n        for (int Id : From.Succs) {\n          if (!Seen.insert(Id).second)\n            continue;\n          if (Id < 0 || Id >= static_cast<int>(Func.Blocks.size()) ||\n              Seen.size() > limits::ir::kMaxReturnedValueWalkBlocks)\n            return false;\n          const MedBlock &Next = Func.Blocks[Id];\n          const auto End = llvm::find_if(Next.Ops, [&](const MedOp &Op) {\n            return Op.Opcode == NdOp::RETURN || Replaces(Op, V);\n          });\n          if (End == Next.Ops.end())\n            Open.push_back(&Next);\n          else if (End->Opcode == NdOp::RETURN)\n            return false;\n        }\n      }\n      return true;\n    };\n    for (int PredId : Blk.Preds) {\n      if (PredId < 0 || PredId >= static_cast<int>(Func.Blocks.size()))\n        continue;\n      auto &Pred = Func.Blocks[PredId];\n      struct Writes {\n        const MedVar *Last = nullptr, *Widest = nullptr;\n      };\n      llvm::SmallDenseMap<uint64_t, Writes, 4> Registers;\n      for (auto Rit = Pred.Ops.rbegin(); Rit != Pred.Ops.rend(); ++Rit) {\n        const MedVar &Out = Rit->Output;\n        if (Out.Kind != MedVar::Reg || Out.Size == 0 ||\n            !TRI.isReturnReg(Out.RegOff))\n          continue;\n        Writes &Known = Registers[Out.RegOff];\n        if (!Known.Last)\n          Known.Last = &Out;\n        if (!Known.Widest || Out.Size > Known.Widest->Size)\n          Known.Widest = &Out;\n      }\n      for (const auto &[Register, Known] : Registers)\n        for (const MedVar *Written : {Known.Last, Known.Widest})\n          if (!ReplacedAfter(Pred, *Written))\n            MarkLive(*Written);\n    }\n  }\n\n  // Seed: parameter register assignments before CALL/INDIR_CALL/tail-call.\n', '      for (uint64_t R : TRI.IntReturnRegs)\n        seedReg(R);\n    }\n\n    for (int PredId : Blk.Preds) {\n      if (PredId < 0 || PredId >= static_cast<int>(Func.Blocks.size()))\n        continue;\n      auto &Pred = Func.Blocks[PredId];\n      const MedVar *Last = nullptr, *Widest = nullptr;\n      for (auto Rit = Pred.Ops.rbegin(); Rit != Pred.Ops.rend(); ++Rit) {\n        if (Rit->Output.Kind == MedVar::Reg &&\n            TRI.isReturnReg(Rit->Output.RegOff) && Rit->Output.Size > 0) {\n          if (!Last)\n            Last = &Rit->Output;\n          if (!Widest || Rit->Output.Size > Widest->Size)\n            Widest = &Rit->Output;\n        }\n      }\n      if (Last)\n        MarkLive(*Last);\n      if (Widest)\n        MarkLive(*Widest);\n    }\n  }\n\n  // Seed: parameter register assignments before CALL/INDIR_CALL/tail-call.\n')]:
   swap(dce,old,new)
 return dst
initial=['dce','phi','pair','return','selects','retselect']
extra=[]
def experiment(dev,hashes,known,d):
 assert Path.cwd().name=='nd' and git('rev-parse','HEAD')==dev
 assert not git('diff','--name-only','--',flags,select,lower,dce)
 src={name:Path(name).read_text()for name in (flags,select,lower,dce)}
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
  (d/'isolation174.json').write_text(json.dumps(results,indent=2,sort_keys=True)+'\n')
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
  assert not git('diff','--name-only','--',flags,select,lower,dce)
  print('Restored scratch sources. All acceptance counts refer to the original build only.')
experiment(*('8ee249b718d49b0173c1aceeeec79f47c4d44908', {'lib/ir/med/flags/MedFlags.cpp': 'af25c3a2e93a299fbae267bca825efe935b35c4f8c1ef9cdcc63f9391da1794e', 'lib/ir/med/pass/MedDominatedSelects.cpp': '2a7f4d99f881cfc84966b565d71862b0fa43e9b16c7e1016840abc1ae82c36e8', 'lib/ir/med/lower/LowToMed.cpp': '630b2cdbe85dbeae6818ae4c73f26bb61a59b7692384fee29260bbad2465090f', 'lib/ir/med/pass/MedDCE.cpp': '98b9b0bf0c9c4c7f17967f592a5851d760dfaa45f696389f290781d2068dc014'}, ['FPCall/ARM32FPCallAbiRT.Verify/armfpc_ff', 'FPCmpHash/ARM32FPCmpHashRT.Verify/armfch_branch', 'FPConv/ARM32FPConvEdgeRT.Verify/armfpc_fcmp', 'FPConvLLVMC/ARM32FPConvEdgeLLVMCRT.Verify/armfpc_fcmp', 'OptStress116/ARM32OptStress116RT.Verify/armo116_bres', 'OptStress138/ARM32OptStress138RT.Verify/armo138_bres', 'OptStress190/ARM32OptStress190RT.Verify/armo190_prim', 'OptStress226/ARM32OptStress226RT.Verify/armo226_cmpsel', 'OptStress58/ARM32OptStress58RT.Verify/armo58_dijkstra', 'OptStress69/ARM32OptStress69RT.Verify/armo69_f32acc', 'CarryChain/ARM32CarryChainRT.Verify/armcc_ovfadd', 'BsrParamReg/X86BsrParamRegRT.Verify/clz_ternary_preserve']),Path(sys.argv[1]))
PY
fi
exit "$rc"
