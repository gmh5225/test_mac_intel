"""Check genuine compiler-produced temporary programs in the native Windows build."""
from pathlib import Path
from xml.etree import ElementTree as ET
import hashlib,json,os,subprocess as sp,sys
project=Path("project").resolve()
build=project/"build-host-link-observations"
out=Path("observations").resolve();out.mkdir(exist_ok=True)
cases={"AArch64_CallAbi.HighCPassesFloatAndForwardedArguments":["NeverDLiftTests"],"AArch64_FP.ZeroCompareFlagsExecuteThroughBothCRoutes":["NeverDLiftTests"],"AArch64_FP.AngleReductionKeepsFloatingViewsAndRounding":["NeverDLiftTests"],"AArch64_FP.HalfPrecisionArithmeticExecutesThroughHighC":["NeverDLiftTests"],"AArch64_FP.SeparateArithmeticKeepsItsRoundingThroughBothCRoutes":["NeverDLiftTests"],"ARM32_CallAbi.SoftFloatExternalTakesItsFloatsInCoreRegisters":["NeverDLiftTests"],"NeverDLiftTest.HostHalfFMAProviderMatchesIndependentIEEEOracle":["NeverDLiftTests"],"X64ContinuationSourceTest.UnsignedWideDivisionKeepsAliasedInputsFlagsAndRefusalState":["NeverDX64ContinuationSourceTests"],"X64ContinuationExportTest.EventDeliveryRoutesOriginalUd2AndDivFaults":["NeverDX64ContinuationExportTests"],"MedMutableSource.WideDivisionRetainsBothDividendAndDivisorHalves":["NeverDMedMutableSourceTests"]}
base='7b1271602c33bdaae3510a9e556142be9d9fe8ff'
candidate='e2cb6e3342e63d20988b9483f305969654b4d102'
def sha(data):return hashlib.sha256(data).hexdigest()
def file(f):
    with f.open("rb") as h:return hashlib.file_digest(h,"sha256").hexdigest()
def save(n,v):(out/(n+".json")).write_text(json.dumps(v,indent=2)+"\n",encoding="utf-8")
def git(*args):return sp.check_output(["git","-C",project,*args],text=True).strip()
def compiler():
    lines=(build/"CMakeCache.txt").read_text(encoding="utf-8").splitlines()
    name=next(l.split("=",1)[1] for l in lines if l.startswith("_neverd_host_test_clang:FILEPATH="))
    c=Path(name);assert c.is_file();return c
groups={}
for n,targets in cases.items():
    for t in targets:groups.setdefault(t,[]).append(n)
role=sys.argv[1]
if role=="targets":
    print(" ".join(sorted(groups)));raise SystemExit
head=git("rev-parse","HEAD")
assert os.name=="nt" and head==(candidate if role=="candidate" else base)
if role=="toolchain":
    compiler_id=list((build/"CMakeFiles").glob("*/CMakeCXXCompiler.cmake"))
    assert any('set(CMAKE_CXX_COMPILER_ID "MSVC")' in f.read_text() for f in compiler_id)
    clang=compiler();ver=sp.check_output([clang,"--version"],text=True).splitlines()[0]
    code={
        "math":"#include <math.h>\nint main(void) { volatile double v = 9; return sqrt(v) != 3; }\n",
        "wide":"typedef unsigned __int128 Wide;\nint main(void) { volatile Wide n = ((Wide)1 << 100) + 7, d = ((Wide)1 << 70) + 1; return n/d != (((Wide)1 << 30)-1) || n%d != (((Wide)1 << 70)-((Wide)1 << 30)+8); }\n"
    }
    checks={}
    for kind,s in code.items():
        f=out/(kind+".c");f.write_text(s,encoding="utf-8");exe=out/(kind+".exe")
        for label,extra in [("before",["-lm"] if kind=="math" else []),("after",["--rtlib=compiler-rt"])]:
            exe.unlink(missing_ok=True)
            proc=sp.run([clang,"-O0","-fno-builtin",f,"-o",exe,*extra],text=True,capture_output=True)
            rc=sp.run([exe]).returncode if proc.returncode==0 else None
            checks[kind+"-"+label]=dict(link=proc.returncode,run=rc,diagnostic=proc.stderr[-2200:],source=sha(s.encode()))
        exe.unlink(missing_ok=True)
    ir='define i1 @f(ptr captures(none) %p, i32 %a) memory(readwrite, inaccessiblemem: none, target_mem: none) {\n  %c = icmp samesign ult i32 %a, 1\n  ret i1 %c\n}\n'
    readers={}
    for binary in dict.fromkeys([clang,Path(os.environ["NEVERD_SOURCE_CLANG"])]):
        proc=sp.run([binary,"-x","ir","-Wno-override-module","-c","-o",os.devnull,"-"],input=ir,text=True,capture_output=True)
        readers[str(binary)]=dict(version=sp.check_output([binary,"--version"],text=True).splitlines()[0],exit=proc.returncode,diagnostic=proc.stderr[-700:])
    save("toolchain",dict(head=head,clang=str(clang),version=ver,checks=checks,ir_readers=readers))
    print(json.dumps(checks));raise SystemExit
if role=="parent":groups={"NeverDMedMutableSourceTests":["MedMutableSource.WideDivisionRetainsBothDividendAndDivisorHalves"]}
rows={}
for group,names in groups.items():
    binary=build/"bin"/(group+".exe");assert binary.is_file()
    report=out/(role+"-"+group+".xml");log=out/(role+"-"+group+".log")
    with log.open("wb") as f:
        proc=sp.run([binary,"--gtest_filter="+":".join(names),"--gtest_output=xml:"+str(report)],cwd=build,stdout=f,stderr=sp.STDOUT,timeout=2400)
    cases_out={}
    for t in ET.parse(report).iter("testcase"):
        n=t.get("classname")+"."+t.get("name")
        cases_out[n]="failed" if t.find("failure") is not None or t.find("error") is not None else "skipped" if t.find("skipped") is not None or t.get("status")!="run" else "passed"
    assert set(cases_out)==set(names)
    rows[group]=dict(tests=cases_out,status=proc.returncode,xml=file(report),log=file(log),binary=file(binary))
okay=all(set(t["tests"].values())=={"passed"} and t["status"]==0 for t in rows.values())
if role=="parent":
    output=log.read_text(encoding="utf-8",errors="replace")
    okay=proc.returncode==1 and ("__udivti3" in output or "__divti3" in output) and "undefined symbol" in output.lower()
receipt=build/"neverd-build-receipt.json";assert json.loads(receipt.read_bytes())["status"]=="success"
save(role,dict(head=head,llvm=git("rev-parse","HEAD:third_party/llvm-project"),tests=rows,build=file(receipt),ok=okay))
print({k:v["tests"] for k,v in rows.items()},flush=True)
if role=="candidate":
    assert len(rows)==4 and sum(len(v["tests"]) for v in rows.values())==10
    assert okay
