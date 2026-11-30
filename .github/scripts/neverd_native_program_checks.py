"""Run each registered test on the original host executable, with the original fixture inputs."""
from pathlib import Path
from xml.etree import ElementTree as ET
import hashlib
import json
import os
import subprocess as sp
import sys
project=Path("project").resolve()
build=project/"build-program-observations"
out=Path("observations").resolve();out.mkdir(exist_ok=True)
cases={"LLVMScalarAssumeCompiled.LoopMatchesIndependentUnsignedArithmetic":["NeverDLLVMScalarEquivalenceTests"],"LLVMScalarDecisionCompiled.ProductRecurrenceMatchesIndependentOracle":["NeverDLLVMScalarEquivalenceTests"],"LLVMScalarDecisionCompiled.ShiftBackedgesMatchIndependentArithmetic":["NeverDLLVMScalarEquivalenceTests"],"LLVMScalarDecisionCompiled.DeepOneAndTwoBackedgeOracles":["NeverDLLVMScalarEquivalenceTests"],"LLVMScalarDemandCompiled.NonlinearRecurrenceMatchesIndependentO0O2Oracle":["NeverDLLVMScalarEquivalenceTests"],"LLVMScalarProjectionCompiled.OriginalAggregateAndWindowsMatchOracle":["NeverDLLVMScalarResultProjectionTests"],"LLVMScalarStateCompiled.OriginalAndAggregateBridgeMatchAtO0AndO2":["NeverDLLVMScalarStateProjectionTests"],"LLVMScalarStateCompiled.MixedWidthsAndUnalignedWindowsMatchByteOracle":["NeverDLLVMScalarStateProjectionTests"],"LLVMScalarInputsCompiled.LoopInputsMatchIndependentO0O2Oracle":["NeverDLLVMScalarInputProjectionTests"],"DevirtualizationSourceTest.CLIStoreSeparationKeepsEffectsAndReturn":["NeverDDevirtualizationSourceTests"],"DevirtualizationSourceTest.CLIRegisterCasesCoverEveryMemoryEffect":["NeverDDevirtualizationSourceTests"],"DevirtualizationSourceTest.CLIChecksEntryAlignmentBeforeStateCommit":["NeverDDevirtualizationSourceTests"],"LLVMScalarSourceCompiled.GuardProposalsMatchIndependentUnsignedOracle":["NeverDLLVMScalarLoopRecoveryTests"],"ELFARM32ModeTest.UnmarkedObjectRequiresAnExactFunctionMode":["NeverDLiftTests"],"ELFARM32ModeTest.DecompilesCallsAcrossARMAndThumbRegions":["NeverDLiftTests"],"JumpTableJoinedGuard.GeneratedSourceExecutesJoinedEqualityAndRange":["NeverDJumpTableTests","NeverDLiftTests"],"JumpTableJoinedGuard.GeneratedSourceExecutesEntryAndLoopSelections":["NeverDJumpTableTests","NeverDLiftTests"],"JumpTableJoinedGuard.GeneratedSourceExecutesAWideJoinedDomain":["NeverDJumpTableTests","NeverDLiftTests"],"ModuleAdjacentTable.BothCSourceRoutesExecuteEveryMaskedIndex":["NeverDJumpTableTests","NeverDLiftTests"]}
base="3c8f2121ba2ac4b50c95d967774061a6232e3ad7"
candidate="8c430dd801b004ff3da90fe0c0837e23bce7e0a1"
def sha(f):
    with f.open("rb") as stream:return hashlib.file_digest(stream,"sha256").hexdigest()
def git(*args):return sp.check_output(["git","-C",project,*args],text=True).strip()
def save(f,value):f.write_text(json.dumps(value,indent=2)+"\n",encoding="utf-8")
def target(t):return build/"bin"/(t+".exe" if os.name=="nt" else t)
groups={}
for name,targets in cases.items():
    for t in targets:groups.setdefault(t,[]).append(name)
role=sys.argv[1]
if role=="targets":
    print(" ".join(sorted(groups)))
    raise SystemExit
head=git("rev-parse","HEAD")
assert head==(base if role=="parent" else candidate)
rows={}
if role=="parent":groups={"NeverDLLVMScalarEquivalenceTests":["LLVMScalarAssumeCompiled.LoopMatchesIndependentUnsignedArithmetic"]}
for group,names in groups.items():
    binary=target(group);assert binary.is_file(),binary
    report=out/(role+"-"+group+".xml");log=out/(role+"-"+group+".log")
    with log.open("wb") as stream:
        proc=sp.run([binary,"--gtest_filter="+":".join(names),"--gtest_output=xml:"+str(report)],cwd=build,stdout=stream,stderr=sp.STDOUT,timeout=1800)
    records=list(ET.parse(report).iter("testcase"))
    assert {r.get("classname")+"."+r.get("name") for r in records}==set(names)
    data={r.get("classname")+"."+r.get("name"):("failed" if r.find("failure") is not None or r.find("error") is not None else "skipped" if r.find("skipped") is not None or r.get("status")!="run" else "passed") for r in records}
    text=log.read_text(encoding="utf-8",errors="replace")
    rows[group]=dict(tests=data,status=proc.returncode,xml=sha(report),log=sha(log),binary=sha(binary))
    if role=="parent":assert proc.returncode==1 and len(records)==1 and "not recognized as an internal or external command" in text and "assume-oracle" in text,text[-4000:]
assert role=="parent" or (len(cases)==19 and sum(len(v["tests"]) for v in rows.values())==23)
ok=role=="parent" or all(v["status"]==0 and set(v["tests"].values())=={"passed"} for v in rows.values())
receipt=build/"neverd-build-receipt.json"
assert json.loads(receipt.read_bytes())["status"]=="success"
save(out/(role+".json"),dict(head=head,llvm=git("rev-parse","HEAD:third_party/llvm-project"),tests=rows,build=sha(receipt),ok=ok))
print({k:(v["status"],v["tests"]) for k,v in rows.items()},flush=True)
assert ok
