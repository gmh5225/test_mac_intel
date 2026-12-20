from pathlib import Path
import hashlib
import io
import json
import os
import platform
import random
import shutil
import subprocess as sp
import sys
import tempfile
import xml.etree.ElementTree as ET
from elftools.elf.elffile import ELFFile

import corpus

root = Path(__file__).resolve().parent
neverd = root.parent / "neverd"
capstone = neverd / "third_party/capstone"
llvm_source = neverd / "third_party/llvm-project"
out = root.parent / "product-evidence"
out.mkdir(exist_ok=True)
meta = json.loads((root / "source.json").read_bytes())


def save(name, value):
    (out / (name + ".json")).write_text(json.dumps(value, indent=2) + "\n")


def get(*args, **kwargs):
    return sp.check_output(args, text=True, **kwargs).strip()


def git(repo, *args):
    return get("git", "-C", repo, *args)


def run(args, label, cwd=None):
    print(label, flush=True)
    with (out / (label + ".log")).open("w") as log:
        result = sp.run(args, cwd=cwd, stdout=log, stderr=sp.STDOUT)
    if result.returncode:
        print((out / (label + ".log")).read_text(errors="replace")[-5000:], flush=True)
        result.check_returncode()


assert git(neverd, "rev-parse", "HEAD") == meta["dev"]
assert git(neverd, "rev-parse", "HEAD:third_party/capstone") == git(capstone, "rev-parse", "HEAD") == meta["checkout"]
remote = git(llvm_source, "ls-remote", "origin", "refs/heads/main").split()[0]
if git(llvm_source, "rev-parse", "HEAD") != remote:
    run(["git", "-C", llvm_source, "fetch", "--depth", "1", "origin", "refs/heads/main"], "refresh-llvm")
    run(["git", "-C", llvm_source, "checkout", "--detach", "FETCH_HEAD"], "checkout-llvm")
assert git(llvm_source, "rev-parse", "HEAD") == remote
assert all(hashlib.sha256((root / k).read_bytes()).hexdigest() == v for k, v in meta["patches"].items())
save("source", dict(meta, llvm=remote, llvm_main_at_start=remote, prebuilt=False))
save("cpu", json.loads(get("lscpu", "--json")))
work = Path(tempfile.mkdtemp(dir=os.environ["RUNNER_TEMP"]))

try:
    import fetch, bench
    folder=work/'inputs'
    save("inputs",fetch.get(folder))
    save("samples",json.loads((folder/"samples.json").read_bytes()))
    deps={}; checks={}
    contract=("NeverDX86DecodeDetailTests","NeverDX86EncodingAccuracyTests","NeverDX86NoIndexAddressTests","NeverDX86VectorEncodingModeTests","NeverDX86InstructionCoverageTests")
    def check(stage,name,labels):
        report=out/(stage+"-"+name+".xml")
        run(["ctest","--test-dir",build,"-C","Release","--no-tests=error","--parallel","4","--output-on-failure","--output-junit",report,"-L","^("+"|".join(labels)+")$"],stage+"-"+name)
        cases=ET.parse(report).findall(".//testcase")
        names=sorted(z.attrib["name"] for z in cases)
        assert len(names)>0 and len(names)==len(set(names))
        assert not any(z.find(k) is not None for z in cases for k in ("failure","error","skipped"))
        checks[stage+"-"+name]=dict(count=len(names),digest=hashlib.sha256(json.dumps(names).encode()).hexdigest())
        save("checks",checks)
        return names
    def receipt(stage):
        r=json.loads((build/"neverd-build-receipt.json").read_bytes())
        assert r["status"]=="success"
        deps[stage]=json.loads((build/"neverd-dependency-inputs.json").read_bytes())
        assert deps[stage]==deps["base"]
        assert git(llvm_source,"rev-parse","HEAD")==remote
        save("receipt-"+stage,r)
        save("deps",deps)

    build = work / "build"
    run(["cmake", "-S", neverd, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
         "-DCMAKE_C_COMPILER=clang-18", "-DCMAKE_CXX_COMPILER=clang++-18", "-DNEVERD_ENABLE_SEMANTIC_TESTS=ON",
         "-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers",
         "-DNEVERD_LLVM_PREBUILT=OFF", "-DBUILD_TESTING=ON", "-DNEVERD_ENABLE_WEB_ANALYSIS=OFF",
         "-DNEVERD_ENABLE_CPU_EMULATION=OFF", "-DNEVERD_ENABLE_DRIVER_EMULATION=OFF",
         "-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF", "-DNEVERD_BUILD_GUI=OFF", "-DNEVERD_BUILD_WORKER=ON", "-DNEVERD_ENABLE_SIMDJSON=ON"], "configure")
    assert "NEVERD_LLVM_PREBUILT:BOOL=OFF" in (build / "CMakeCache.txt").read_text()

    targets=("NeverDFunctionDisasmCAPITests","NeverDSessionFunctionDiscoveryTests","NeverDSessionCAPITests")
    reg="FunctionDisasm|SessionFunctionDiscovery|OperandFormat|OperandEnums|Disassembly|InstructionFlow|ReferencePagesReuse"
    tests,images,libs={}, {}, {}
    guard=("NeverDFastDecompileTests","NeverDLanguageEHTests","NeverDCOFFExceptionModelTests","NeverDTypesTests","NeverDReturnContractTests","NeverDX86VirtualizationSourceTests","NeverDLLVMCValueTests")
    full=os.environ["PROBE_PROFILE"]=="grid"
    extra=(*guard,"NeverDSemanticTests")if full else ()
    focused=("NeverDX87CallGraphTests","NeverDRegistrationCalleeStackTests","NeverDExceptionEdgeTests")
    workers=("neverd-worker","neverd-worker-protocol-tests","neverd-worker-protocol-fallback-tests","neverd-worker-test-server")
    namesets={}
    def grid(stage,name,groups,pattern=None):
        report=out/(stage+"-"+name+".xml")
        cmd=["ctest","--test-dir",build,"-C","Release","--no-tests=error","--parallel","4",
             "--output-on-failure","--output-junit",report]
        if groups:cmd+=["-L","^("+"|".join(groups)+")$"]
        if pattern:cmd+=["-R",pattern]
        print(stage,name,flush=True)
        with (out/(stage+"-"+name+".log")).open("w") as log:
            status=sp.run(cmd,stdout=log,stderr=sp.STDOUT).returncode
        tests=ET.parse(report).findall(".//testcase")
        keys=sorted(i.attrib["name"]for i in tests)
        assert len(keys)==len(set(keys)) and keys
        failed=[z.attrib["name"]for z in tests if any(z.find(k)is not None for k in ("error","failure","skipped"))]
        namesets[stage+"-"+name]=dict(total=len(keys),digest=hashlib.sha256(json.dumps(keys).encode()).hexdigest(),failed=failed,rc=status)
        save("full-grid",namesets)
        print(stage,name,len(keys),failed[:10],flush=True)
    assert shutil.which("ld.lld")

    for stage in ("base","entry"):
        if stage=="entry":run(["git","apply","--whitespace=error","--index",root/(stage+".patch")],"apply-"+stage,neverd)
        assert git(neverd,"write-tree")==meta[stage+"_tree"]
        run([sys.executable,neverd/"scripts/build.py",build,"--target","LLVMSwiftDemangle",
            "neverd_shared",*targets,*contract,*focused,*workers,*extra,"--parallel",str(min(6,os.cpu_count() or 1))],"build-"+stage,neverd)
        assert git(neverd,"write-tree")==meta[stage+"_tree"]
        assert not git(neverd,"diff","--name-only","--","lib","unittests","tools/neverd-worker","include")
        assert git(capstone,"rev-parse","HEAD")==meta["checkout"] and not git(capstone,"diff","--name-only")
        receipt(stage)
        names=check(stage,"contract",contract)
        xml=out/(stage+".xml")
        with (out/("tests-"+stage+".log")).open("w") as log:
            result=sp.run(["ctest","--test-dir",build,"-C","Release","--no-tests=error","--parallel","4","--output-on-failure",
                   "--output-junit",xml,"-L","^("+"|".join(targets)+")$","-R",reg],stdout=log,stderr=sp.STDOUT)
        cases=ET.parse(xml).findall(".//testcase")
        tests[stage]=dict(names=sorted(z.attrib["name"] for z in cases),rc=result.returncode,
                         failed=[z.attrib["name"] for z in cases if any(z.find(k) is not None for k in ("failure","error","skipped"))])
        save("sdk-tests",tests)
        print(stage,len(cases),tests[stage]["failed"],flush=True)
        library = build / "bin/libneverd.so"
        assert library.is_file()
        libs[stage]=work/(stage+".so")
        shutil.copyfile(library,libs[stage])
        images[stage]=dict(tree=meta[stage+"_tree"],sha256=hashlib.sha256(library.read_bytes()).hexdigest())
        worker=build/"bin/neverd-worker"
        shutil.copy2(worker,work/(stage+".worker"))
        images[stage]["worker"]=hashlib.sha256(worker.read_bytes()).hexdigest()
        save("images",images)
        grid(stage,"worker",(),r"^NeverDWorker(Protocol|ProtocolFallback|Transport|ModeGap)$")
        grid(stage,"projection",focused,r"(X87CallGraphCache|ExceptionCFGSeed|RegistrationEdges|RegistrationCalleeRecursion)[.]|FloatingAndRegistrationProofsSharePendingCallees")
        if not full:continue
        grid(stage,"controls",guard,r"(FastDecompile|FastX86Windows|ExceptionFunctionStorage|COFFExceptionModel|ARMEHABI)[.]|KernelStringArgumentsRequireAnExclusiveStringConsumer|CallbackThroughNamedArgumentOfVariadicOwner|AResultUsedByTheNextCallKeepsItsSsaDefinition|OptionalNameFormatStillUsesAContextVaList|I386TraceAndPerfQueriesReturnBothWords|I386RepeatedOmittedLeafProvesTheReusedIp|I386PciIrqRoutingHasThreeRegisterArguments|I386SeekForwardsOffsetAndStackWhenceThroughThunk|NullFormatDoesNotAliasAnotherEntryAtZero|GovernorStopPartRetainsOnlyThePolicy|EfiPrmRequiresTheSameParameterRecord|NativeEfiCallsUseTheSelectedServicePrototype|SparseKernelArgumentsKeepTheirRegisterPositions")
        grid(stage,"default",("NeverDSemanticTests",))
    assert images["base"]["sha256"]!=images["entry"]["sha256"]
    assert checks["entry-contract"]==checks["base-contract"]
    assert images["base"]["worker"]!=images["entry"]["worker"]
    os.environ["NEVERD_THREADS"]="1"
    run([sys.executable,"-Bu",root/"independent.py",work,out,"12"],"independent")
    summary={}
    for kind in ("","pages"):
        summary[kind or "raw"]=bench.paired(out,libs,folder,kind,12)
        save("timing-summary",summary)
    os.environ.update(NW=str(neverd),WORKER_INPUT=str(work),WORKER_EVIDENCE=str(out))
    run([sys.executable,"-Bu",root/"client.py"],"worker-roundtrip")
    assert tests["base"]==tests["entry"] and not tests["base"]["failed"] and not tests["base"]["rc"]
    assert all(any(term in name for name in tests["base"]["names"])for term in ("RawAndRecoveredRows","LinearListingUsesFirstExact","OperandEnums","InstructionFlow"))
    assert namesets["entry-worker"]["total"]==4
    for key in ("worker","projection"):
        assert all(not namesets[tag+"-"+key]["rc"] and not namesets[tag+"-"+key]["failed"] for tag in ("base","entry"))
    assert namesets["entry-projection"]["total"]==namesets["base-projection"]["total"]+2
    if full:assert namesets["entry-default"]["total"]>=16009 and namesets["entry-controls"]["total"]>=275
    for key in (("default","controls") if full else ()):
        assert namesets["entry-"+key]==namesets["base-"+key] and not namesets["entry-"+key]["rc"] and not namesets["entry-"+key]["failed"]
    save("complete",dict(complete=True,timing=summary,llvm=remote,patch_hashes=meta["patches"]))
finally:
    size = sum(f.stat().st_size for f in work.rglob("*") if f.is_file() and not f.is_symlink())
    shutil.rmtree(work)
    save("cleanup", dict(removed=not work.exists(), bytes=size))
