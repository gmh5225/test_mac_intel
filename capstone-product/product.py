from pathlib import Path
import hashlib
import json
import os
import platform
import random
import shutil
import subprocess as sp
import sys
import tempfile
import xml.etree.ElementTree as ET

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
    archives = {
        "mipsel-busybox": ("mipsel",
                           "3d154a0681a75938b7c27f2bd40625852d37471fb768c98ea3c98019111d1352",
                           "b273e6e65483b7d68b684e951fb5498afb191f1d3c8fa637abd944b12e3169d0"),
        "mips64el-busybox": ("mips64el",
                             "dccccdabb87cf616c950b72987116c0c5a4f3781e95dac4759899126ac7a285b",
                             "fe09dab618b7cc324c511e5ffd172e167703fa2e35667481b9f5031cd6736f47"),
    }
    inputs = {}
    for name, (isa, package_digest, binary_digest) in archives.items():
        package = work / (name + ".deb")
        url = ("https://deb.debian.org/debian/pool/main/b/busybox/"
               f"busybox-static_1.35.0-4+deb12u1+b1_{isa}.deb")
        run(["curl", "--fail", "--location", "--silent", "--show-error",
             "--retry", "4", "--max-time", "120", url, "-o", package], "download-" + name)
        assert hashlib.sha256(package.read_bytes()).hexdigest() == package_digest
        binary = corpus.deb_binary(package, "busybox")
        assert hashlib.sha256(binary).hexdigest() == binary_digest
        (work / (name + ".elf")).write_bytes(binary)
        inputs[name] = dict(elf=binary_digest, text=hashlib.sha256(corpus.elf_text(binary)).hexdigest())
        package.unlink()
    (work / "samples.json").write_text(json.dumps(list(archives)))
    save("inputs", inputs)

    build = work / "build"
    run(["cmake", "-S", neverd, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
         "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++",
         "-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers",
         "-DNEVERD_LLVM_PREBUILT=OFF", "-DBUILD_TESTING=ON", "-DNEVERD_ENABLE_WEB_ANALYSIS=OFF",
         "-DNEVERD_ENABLE_CPU_EMULATION=OFF", "-DNEVERD_ENABLE_DRIVER_EMULATION=OFF",
         "-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF", "-DNEVERD_BUILD_GUI=OFF"], "configure")
    assert "NEVERD_LLVM_PREBUILT:BOOL=OFF" in (build / "CMakeCache.txt").read_text()
    stages = ("base", "entry")
    targets = ("NeverDFunctionDisasmCAPITests",)
    records, images, tests = {}, {}, {}
    for stage in stages:
        if stage == "entry":
            run(["git", "apply", "--index", root / "capstone.patch"], "apply-capstone.patch", capstone)
        trees = [git(repo, "write-tree") for repo in (neverd, capstone)]
        assert trees[1] == meta[stage + "_tree"]
        run([sys.executable, neverd / "scripts/build.py", build, "--target",
             "LLVMSwiftDemangle", "neverd_shared", *targets, "--parallel", "4"], "build-" + stage, neverd)
        assert git(llvm_source, "rev-parse", "HEAD") == remote
        assert [git(repo, "write-tree") for repo in (neverd, capstone)] == trees
        assert not git(capstone, "diff", "--name-only")
        assert not git(neverd, "diff", "--name-only", "--", "lib/sdk")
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
    assert records["base"] == records["entry"] and tests["base"] == tests["entry"]
    assert images["base"]["sha256"] != images["entry"]["sha256"]
    save("records", records["base"])
    save("images", images)

    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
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
    save("complete", dict(complete=True, tests=tests, records=len(records["base"]),
                          llvm=remote, timings=len(blocks), patch_hashes=meta["patches"]))
finally:
    size = sum(f.stat().st_size for f in work.rglob("*") if f.is_file() and not f.is_symlink())
    shutil.rmtree(work)
    save("cleanup", dict(removed=not work.exists(), bytes=size))
