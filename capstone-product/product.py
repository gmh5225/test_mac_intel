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
        package = work / (name + ".download")
        run(["curl", "--fail", "--location", "--silent", "--show-error",
             "--retry", "4", "--max-time", "120", sample["url"], "-o", package], "download-" + name)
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
        elif sample.get("foreign"):
            assert hashlib.sha256(image).hexdigest()==sample["package"]
            binary=corpus.deb_binary(package,"ls")
            text=corpus.elf_text(binary)
            assert hashlib.sha256(text).hexdigest()==sample["text"]
            elf=ELFFile(io.BytesIO(binary))
            sample["text_address"]=elf.get_section_by_name(".text")["sh_addr"]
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
    run(["git","apply","--index",root/"tests.patch"],"tests-apply",neverd)
    build=work/"build"
    portable=os.environ["PROBE_PROFILE"]=="portable"
    switches=["-DNEVERD_ENABLE_"+x+"=OFF" for x in ("HIGHWAY","SIMDUTF","SIMDJSON","TBB","MIMALLOC")] if portable else []
    run(["cmake","-S",neverd,"-B",build,"-G","Ninja","-DCMAKE_BUILD_TYPE=Release",
         "-DCMAKE_C_COMPILER=clang","-DCMAKE_CXX_COMPILER=clang++",
         "-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers",
         "-DNEVERD_LLVM_PREBUILT=OFF","-DBUILD_TESTING=ON","-DNEVERD_ENABLE_WEB_ANALYSIS=OFF",
         "-DNEVERD_ENABLE_CPU_EMULATION=OFF","-DNEVERD_ENABLE_DRIVER_EMULATION=OFF",
         "-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF","-DNEVERD_BUILD_GUI=OFF",*switches],"configure")
    assert "NEVERD_LLVM_PREBUILT:BOOL=OFF" in (build/"CMakeCache.txt").read_text()
    if portable:os.environ['NEVERD_THREADS']='1'
    targets=("NeverDFunctionDisasmCAPITests", "NeverDSessionCAPITests")
    code=neverd/"lib/sdk/capi/NeverDCAPIDisasm.cpp"
    stages=("base","entry")
    records,images,tests,configs={},{},{},{}
    libraries={}
    def compile_sdk(stage, extra):
        run([sys.executable,neverd/"scripts/build.py",build,"--target","LLVMSwiftDemangle","neverd_shared",*extra,
             "--parallel",str(min(8,os.cpu_count() or 1))],"build-"+stage,neverd)
        assert git(llvm_source,"rev-parse","HEAD")==remote
        assert git(capstone,"rev-parse","HEAD")==meta["checkout"] and not git(capstone,"diff","--name-only")
        receipt=json.loads((build/"neverd-build-receipt.json").read_bytes())
        assert receipt["status"]=="success"
        deps=json.loads((build/"neverd-dependency-inputs.json").read_bytes())
        config=dict(deps=deps,compiler=get("clang","--version"),portable=portable,switches=switches,
                    threads=os.environ.get("NEVERD_THREADS","default"),targets=receipt["options"])
        configs[stage]=config
        save("configs",configs)
        assert deps==configs["base"]["deps"]
        dest=work/(stage+".so")
        shutil.copyfile(build/"bin/libneverd.so",dest)
        libraries[stage]=dest
        return dest
    def compare(lib,n=0,reverse=0,**kwargs):
        return json.loads(get("setarch",platform.machine(),"-R",sys.executable,root/"compare.py",lib,work,str(n),str(reverse),**kwargs))
    def suite(stage):
        xml=out/(stage+".xml")
        args=["ctest","--test-dir",build,"--no-tests=error","--parallel","4","--output-on-failure",
            "--output-junit",xml,"-L","^("+"|".join(targets)+")$",
            "-R","FunctionDisasm|OperandEnums|DisassemblyStates|NativeTextDisassembly|NativeDisassemblyUses|RelocatedImmediatesAre|X86AsmDisplay"]
        print("tests-"+stage,flush=True)
        with (out/("tests-"+stage+".log")).open("w") as log:
            proc=sp.run(args,stdout=log,stderr=sp.STDOUT)
        tests[stage]=[dict(name=c.attrib["name"],ok=not any(c.find(k) is not None for k in ("failure","error","skipped"))) for c in ET.parse(xml).findall(".//testcase")]
        save("tests",tests)
        if proc.returncode:print((out/("tests-"+stage+".log")).read_text()[-2400:],flush=True)
    for stage in stages:
        if stage=="entry":
            run(["git","apply","--index",root/"sdk.patch"],"sdk-apply",neverd)
        tree=git(neverd,"write-tree")
        assert tree==meta[stage+"_tree"]
        lib=compile_sdk(stage,targets)
        assert git(neverd,"write-tree")==tree
        assert not git(neverd,"diff","--name-only","--","lib/sdk","unittests")
        suite(stage)
        images[stage]=dict(tree=tree,sha256=hashlib.sha256(lib.read_bytes()).hexdigest(),code=hashlib.sha256(code.read_bytes()).hexdigest())
        regular=compare(lib)["records"]
        assert regular==compare(lib,reverse=1)["records"]
        records[stage]=regular
        save("records-"+stage,regular)
        save("images",images)
    assert images["base"]["sha256"]!=images["entry"]["sha256"]
    assert records["base"]==records["entry"]
    fixed=min(os.sched_getaffinity(0))
    def bind():os.sched_setaffinity(0,{fixed})
    if os.environ["PROBE_PROFILE"]=="default":
        # A separate, non-timed library for per-phase accounting; restore the checkout before timing.
        run(["git","restore","--worktree","--source=HEAD","--",code],"restore-base",neverd)
        assert hashlib.sha256(code.read_bytes()).hexdigest()==images["base"]["code"]
        run([sys.executable,root/"instrument.py",code],"instrument",neverd)
        probe=compile_sdk("probe",())
        with (out/"phases.log").open("w") as log:
            phase=compare(probe,3,stderr=log,preexec_fn=bind)
        assert all(all(records["base"][k][key]==v for key,v in row.items()) for k,row in phase["records"].items())
        run(["git","restore","--worktree","--",code],"restore-entry",neverd)
        assert hashlib.sha256(code.read_bytes()).hexdigest()==images["entry"]["code"]
    os.sched_setaffinity(0,{fixed})
    active=work/"libneverd.so"
    blocks=[]
    labels=[tag+suffix for tag in stages for suffix in ("","-copy")]
    rng=random.Random(os.environ["RUNNER_NAME"]+os.environ["GITHUB_RUN_ID"])
    for stage in stages: shutil.copyfile(libraries[stage],work/(stage+"-copy.so"))
    for index in range(15):
        rng.shuffle(labels)
        block={}
        for tag in labels:
            side=tag.split("-")[0]
            shutil.copyfile(work/(tag+".so"),active)
            assert hashlib.sha256(active.read_bytes()).hexdigest()==images[side]["sha256"]
            result=compare(active,16,index%2)
            assert all(all(records["base"][k][key]==v for key,v in row.items()) for k,row in result["records"].items())
            block[tag]=dict(steady=result["timing"],first=result["first"])
        blocks.append(block)
        save("timings",blocks)
    assert tests["base"]==tests["entry"] and len(tests["base"])>=9
    assert all(t["ok"] for t in tests["entry"]) and any("RawRowsKeepCanonical" in t["name"] for t in tests["entry"])
    save("complete",dict(complete=True,tests=len(tests["entry"]),records=len(records["base"]),llvm=remote,core=fixed,
                         timings=len(blocks),patch_hashes=meta["patches"],profile=os.environ["PROBE_PROFILE"]))
finally:
    size=sum(f.stat().st_size for f in work.rglob("*") if f.is_file() and not f.is_symlink())
    shutil.rmtree(work)
    save("cleanup",dict(removed=not work.exists(),bytes=size))
