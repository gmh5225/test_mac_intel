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
    samples = json.loads((root / "inputs.json").read_bytes())
    inputs = {}
    for name, sample in samples.items():
        if name == "openblas-i386-nehalem":
            prev = "openblas-i386-core2"
            assert all(samples[prev][k] == sample[k] for k in ("url", "package", "binary", "member", "extension", "text_address"))
            os.link(work / (prev + sample["extension"]),work / (name + sample["extension"]))
            inputs[name] = inputs[prev]
            continue
        package = work / (name + ".download")
        run(["curl", "--fail", "--location", "--silent", "--show-error",
             "--retry", "4", "--retry-all-errors", "--max-time", "120", sample["url"], "-o", package], "download-" + name)
        image = package.read_bytes()
        if "dll" in sample:
            assert hashlib.sha256(image).hexdigest() == sample["package"]
            binary = sp.check_output([shutil.which("7zz") or "7z", "x", package, "-so", sample["dll"]])
            assert hashlib.sha256(binary).hexdigest() == sample["binary"]
            import struct
            pe = struct.unpack_from("<I", binary, 60)[0]
            assert binary[pe:pe+4] == b"PE\0\0" and struct.unpack_from("<H", binary, pe+4)[0] == 332
            base = struct.unpack_from("<I", binary, pe+24+28)[0]
            table = pe + 24 + struct.unpack_from("<H", binary, pe+20)[0]
            section, = [v for v in range(table, table + 40*struct.unpack_from("<H",binary,pe+6)[0], 40) if binary[v:v+8].rstrip(b"\0") == b".text"]
            extent, va, raw, offset = struct.unpack_from("<IIII", binary, section+8)
            text = binary[offset:offset+min(raw,extent)]
            assert sample["starts"] == [base+va+at for at in sample["offsets"]]
        elif "member" in sample:
            assert hashlib.sha256(image).hexdigest() == sample["package"]
            binary = corpus.deb_binary(package, name, sample["member"])
            text = corpus.elf_text(binary)
            elf = ELFFile(io.BytesIO(binary))
            assert elf.get_section_by_name(".text")["sh_addr"] == sample["text_address"]
        else:
            binary = image
            text = corpus.pe_text(binary)
        assert hashlib.sha256(binary).hexdigest() == sample["binary"]
        (work / (name + sample["extension"])).write_bytes(binary)
        inputs[name] = dict(binary=sample["binary"], text=hashlib.sha256(text).hexdigest())
        package.unlink()
    (work / "samples.json").write_text(json.dumps(samples))
    save("inputs", inputs)

    assert git(neverd,"write-tree")==meta["original_tree"]
    steps=json.loads((root/"commits.json").read_bytes())
    assert steps[-1]["commit"]==meta["tested_capstone"]
    assert git(neverd,"rev-parse","HEAD:third_party/capstone")==steps[0]["old"]
    grid=os.environ["PROBE_PROFILE"]=="grid"
    assert all(not os.environ.get(k) for k in ("NEVERD_SEMANTIC_HIGHC","NEVERD_SEMANTIC_LLVMC"))
    def apply():
        for step in steps:
            assert git(capstone,"rev-parse","HEAD")==step["old"]
            sp.run(["git","-C",capstone,"apply","--index","--whitespace=error","-"],input=step["patch"].encode(),check=True)
            assert git(capstone,"write-tree")==step["tree"]
            commit=sp.check_output(["git","-C",capstone,"hash-object","-w","-t","commit","--stdin"],input=step["body"].encode()).decode().strip()
            assert commit==step["commit"]
            run(["git","-C",capstone,"checkout","--detach",commit],"bind-"+commit[:8])
        assert git(capstone,"rev-parse","HEAD")==meta["tested_capstone"]
        run(["git","add","--","third_party/capstone"],"bind-pointer",neverd)
        assert git(neverd,"write-tree")==meta["bumped_tree"]
        assert git(neverd,"diff","--cached","--name-only",meta["fixed_tree"])=="third_party/capstone"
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

    assert git(capstone, "write-tree") == meta["base_tree"]
    build = work / "build"
    run(["cmake", "-S", neverd, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
         "-DCMAKE_C_COMPILER=clang-18", "-DCMAKE_CXX_COMPILER=clang++-18", "-DNEVERD_ENABLE_SEMANTIC_TESTS=ON",
         "-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers",
         "-DNEVERD_LLVM_PREBUILT=OFF", "-DBUILD_TESTING=ON", "-DNEVERD_ENABLE_WEB_ANALYSIS=OFF",
         "-DNEVERD_ENABLE_CPU_EMULATION=OFF", "-DNEVERD_ENABLE_DRIVER_EMULATION=OFF",
         "-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF", "-DNEVERD_BUILD_GUI=OFF"], "configure")
    assert "NEVERD_LLVM_PREBUILT:BOOL=OFF" in (build / "CMakeCache.txt").read_text()
    # Only the first machine installs the full cross-compiler and runs the grid.
    # Confirm the pre-existing SDK failure with an unmodified dev and next.
    def check_varg(stage,broken=False):
        report=out/(stage+"-varg.xml")
        cmd=["ctest","--test-dir",build,"-C","Release","--no-tests=error","--parallel","3",
             "--output-on-failure","--output-junit",report,"-L","^NeverDSemanticTests$",
             "-R","OptStress86HighC/X64OptStress86RT"]
        with (out/(stage+"-varg.log")).open("w") as log:
            status=sp.run(cmd,stdout=log,stderr=sp.STDOUT).returncode
        cases=ET.parse(report).findall(".//testcase")
        assert len(cases)==3
        observed={}
        for c in cases:
            assert c.find("skipped") is None and c.find("error") is None
            name=c.attrib["name"].split("  #")[0].split("/")[-1]
            assert name not in observed
            failed=c.find("failure") is not None
            observed[name]=failed
            if failed:
                msg=c.findtext("system-out","")
                short={"x64o86_vargp":"vs","x64o86_vargpm":"vm","x64o86_vargp2":"v2"}[name]
                assert "UC_ERR_READ_UNMAPPED" in msg and "x64o86_"+short+"("+", ".join(["0"]*6+["0.0"]*8)+");" in msg
        assert set(observed)=={"x64o86_vargp","x64o86_vargpm","x64o86_vargp2"}
        save(stage+"-varg",dict(code=status,cases=observed))
        assert status==(8 if broken else 0) and all(v==broken for v in observed.values())
    if grid:
        assert git(neverd,"write-tree")==meta["original_tree"]
        run([sys.executable,neverd/"scripts/build.py",build,"--target","LLVMSwiftDemangle","NeverDSemanticTests",
             "--parallel",str(min(6,os.cpu_count() or 1))],"build-original",neverd)
        assert git(neverd,"write-tree")==meta["original_tree"] and git(capstone,"rev-parse","HEAD")==meta["base"]
        assert git(llvm_source,"rev-parse","HEAD")==remote
        saved=json.loads((build/"neverd-build-receipt.json").read_bytes())
        assert saved["status"]=="success"
        save("receipt-original",saved)
        deps["original"]=json.loads((build/"neverd-dependency-inputs.json").read_bytes())
        check_varg("original",True)

    # Keep the NeverD change constant on both sides of the Capstone comparison.
    run(["git","apply","--index","--whitespace=error",root/"varg.patch"],"bind-neverd-fix",neverd)
    assert git(neverd,"write-tree")==meta["fixed_tree"]
    assert git(neverd,"diff","--cached","--name-only").splitlines()==meta["fix_files"]
    assert git(capstone,"rev-parse","HEAD")==meta["base"]
    save("never-delta",dict(original=meta["original_tree"],fixed=meta["fixed_tree"],bumped=meta["bumped_tree"]))
    if grid:
        guard=("NeverDHighControlFlowTests","NeverDX86VirtualizationSourceTests","NeverDFPParameterMaskTests")
        run([sys.executable,neverd/"scripts/build.py",build,"--target","NeverDSemanticTests",*guard,
             "--parallel",str(min(6,os.cpu_count() or 1))],"build-fixed",neverd)
        saved=json.loads((build/"neverd-build-receipt.json").read_bytes())
        assert saved["status"]=="success"
        save("receipt-fixed",saved)
        deps["fixed"]=json.loads((build/"neverd-dependency-inputs.json").read_bytes())
        assert deps["fixed"]==deps["original"]
        assert git(neverd,"write-tree")==meta["fixed_tree"] and git(capstone,"rev-parse","HEAD")==meta["base"]
        check_varg("fixed")
        reg=r"VariadicSetupKeepsAnUnusedNamedRegisterSlot|CallbackLoopDoesNotForwardCallClobbers|CallbackSetupStopsAtPredecessorCall|SysVCallbackDoesNotTakeJoinedEntryScratchAndClobber|LoadedSysVCallbackNeedsTheWholeSetupSuffix|CallClobberPhisDoNotInventTrailingArguments|I386ShiftedByteDoesNotConsumeOldUpperLanes|LinkedBTFBindsOnlyTheLoadedCallbackMember|LinkedBTFChecksGuardedSelfDispatch|LinkedBTFIdentifiesTheRegisterParameter"
        outxml=out/"fixed-controls.xml"
        run(["ctest","--test-dir",build,"-C","Release","--no-tests=error","--parallel","4",
             "--output-on-failure","--output-junit",outxml,"-L","^("+"|".join(guard)+")$","-R",reg],"fixed-controls")
        tests=ET.parse(outxml).findall(".//testcase")
        assert len(tests)==10 and not any(c.find(k) is not None for c in tests for k in ("error","failure","skipped"))
        assert {i.attrib["name"].split(".")[-1] for i in tests}==set(reg.split("|"))
        reference=check("fixed","default",("NeverDSemanticTests",))
        assert len(reference)>1000 and any("X64Word16RT" in k for k in reference)
    stages = ("base", "entry")
    targets = ("NeverDFunctionDisasmCAPITests",)
    records, images, tests = {}, {}, {}
    for stage in stages:
        if stage == "entry":
            apply()
        trees = [git(repo, "write-tree") for repo in (neverd, capstone)]
        assert trees[1] == meta[stage + "_tree"]
        assert trees[0]==meta["fixed_tree" if stage=="base" else "bumped_tree"]
        run([sys.executable, neverd / "scripts/build.py", build, "--target",
             "LLVMSwiftDemangle", "neverd_shared", *targets, *contract, "--parallel", str(min(8, os.cpu_count() or 1))],
            "build-" + stage, neverd)
        assert git(llvm_source, "rev-parse", "HEAD") == remote
        assert [git(repo, "write-tree") for repo in (neverd, capstone)] == trees
        assert not git(capstone, "diff", "--name-only")
        assert not git(neverd, "diff", "--name-only", "--", "lib/sdk")
        receipt(stage)
        assert all(v0==deps["base"] for v0 in deps.values())
        names=check(stage,"contract",contract)
        assert git(capstone,"rev-parse","HEAD")==meta["tested_capstone" if stage=="entry" else "base"]
        assert all(any(k in name for name in names) for k in ("X86DecodeDetail","X86NoIndexAddress","X86InstructionCoverage","X86EncodingAccuracy","X86VectorEncodingMode"))
        xml = out / (stage + ".xml")
        run(["ctest", "--test-dir", build, "--no-tests=error", "--parallel", "4",
             "--output-on-failure", "--output-junit", xml, "-L", "^(" + "|".join(targets) + ")$",
             "-R", "FunctionDisasm|OperandEnums|NativeTextDisassembly"], "tests-" + stage)
        cases = ET.parse(xml).findall(".//testcase")
        assert len(cases) >= 8 and all(case.find(key) is None for case in cases
                                       for key in ("failure", "error", "skipped"))
        tests[stage] = [case.attrib["name"] for case in cases]
        library = build / "bin/libneverd.so"
        assert library.is_file()
        for suffix in ("", "-copy"):
            shutil.copyfile(library, work / (stage + suffix + ".so"))
        images[stage] = dict(trees=trees, sha256=hashlib.sha256(library.read_bytes()).hexdigest())
        records[stage] = json.loads(get(sys.executable, root / "compare.py",
                                        work / (stage + ".so"), work))["records"]
    assert all(any(span["legacy"] for span in records["entry"]["avcodec-pe32"][flag].values()) for flag in ("0","1","4"))
    for label in ("openblas-i386-core2","openblas-i386-nehalem"):
        for f in ("0","1","4"):
            spans=records["entry"][label][f]
            assert len(spans)==10 and any(span["packed"] for span in spans.values())
    assert records["base"] == records["entry"] and tests["base"] == tests["entry"]
    assert images["base"]["sha256"] != images["entry"]["sha256"]
    save("records", records["base"])
    save("images", images)

    assert checks["entry-contract"]==checks["base-contract"]
    initial_cores=os.sched_getaffinity(0)
    os.sched_setaffinity(0, {min(initial_cores)})
    active = work / "libneverd.so"
    blocks = []
    labels = [tag + suffix for tag in stages for suffix in ("", "-copy")]
    rng = random.Random(os.environ["RUNNER_NAME"] + os.environ["GITHUB_RUN_ID"])
    for _ in range(15):
        rng.shuffle(labels)
        block = {}
        for tag in labels:
            shutil.copyfile(work / (tag + ".so"), active)
            args = ["setarch", platform.machine(), "-R", sys.executable, root / "compare.py", active, work, "22"]
            result = json.loads(get(*args))
            assert result["records"] == records["base"]
            block[tag] = result["timing"]
        blocks.append(block)
        save("timings", blocks)
    os.sched_setaffinity(0,initial_cores)
    save("sdk-checks",dict(tests=tests,records=len(records["base"]),checks=checks,grid=grid,llvm=remote,timings=len(blocks)))
    if grid:
        assert shutil.which("ld.lld")
        run([sys.executable,neverd/"scripts/build.py",build,"--target","NeverDSemanticTests","--parallel",str(min(6,os.cpu_count() or 1))],"build-default-grid",neverd)
        receipt("grid")
        assert git(neverd,"write-tree")==meta["bumped_tree"]
        assert git(capstone,"write-tree")==meta["entry_tree"] and not git(capstone,"diff","--name-only")
        check_varg("entry")
        names=check("entry","default",("NeverDSemanticTests",))
        assert names==reference and checks["fixed-default"]==checks["entry-default"]
        assert len(names)>1000 and any("X64Word16RT" in k for k in names)
    save("complete", dict(complete=True, tests=tests, records=len(records["base"]),checks=checks,grid=grid,
                          llvm=remote, timings=len(blocks), patch_hashes=meta["patches"]))
finally:
    size = sum(f.stat().st_size for f in work.rglob("*") if f.is_file() and not f.is_symlink())
    shutil.rmtree(work)
    save("cleanup", dict(removed=not work.exists(), bytes=size))
