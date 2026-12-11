from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import os
import subprocess as sp

root = Path(__file__).resolve().parent
source = root.parent / "source"
out = root.parent / "evidence"
out.mkdir()
reference = json.loads((root / "source.json").read_bytes())
patch = root / "regression.patch"
prior = (root / "prior-mapping.c").read_bytes()
assert sha256(patch.read_bytes()).hexdigest() == reference["regression_patch"]
assert sha256(prior).hexdigest() == reference["prior_mapping"]
run = lambda *args: sp.run(args, check=True)
get = lambda *args: sp.check_output(args, text=True).strip()
assert get("git", "-C", source, "rev-parse", "HEAD") == reference["base"]["commit"]
assert get("git", "-C", source, "write-tree") == reference["base"]["tree"]
run("git", "-C", source, "apply", "--index", patch)
assert get("git", "-C", source, "write-tree") == reference["entry"]["tree"]

with TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as folder:
    folder = Path(folder)
    mixed = folder / "mixed"
    mips = folder / "mips"
    def configure(build, cc, arches):
        run("cmake", "-G", "Ninja", "-S", source, "-B", build,
            "-DCMAKE_C_COMPILER=" + cc, "-DCMAKE_CXX_COMPILER=" + ("clang++" if cc == "clang" else "g++"),
            "-DCMAKE_BUILD_TYPE=Release", "-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF",
            "-DCAPSTONE_BUILD_CSTEST=ON", "-DCAPSTONE_USE_DEFAULT_ALLOC=ON",
            "-DCAPSTONE_BUILD_SHARED_LIBS=OFF", "-DCAPSTONE_BUILD_STATIC_LIBS=ON",
            "-DCAPSTONE_BUILD_CSTOOL=OFF", "-DCAPSTONE_BUILD_LEGACY_TESTS=OFF",
            *["-DCAPSTONE_" + arch + "_SUPPORT=ON" for arch in arches])
    configure(mixed, "clang", ("X86", "ARM", "AARCH64", "PPC", "MIPS", "RISCV"))
    configure(mips, "gcc", ("MIPS",))
    for build in (mixed, mips):
        run("cmake", "--build", build, "--target", "mips_scan", "mips_single", "--parallel", "4")
        run("ctest", "--test-dir", build, "--output-on-failure", "--no-tests=error",
            "-R", "^unit_mips_(scan|single)$")

    unit, = mixed.rglob("mips_scan")
    old_mapping = source / "arch/Mips/MipsMapping.c"
    fixed = old_mapping.read_bytes()
    try:
        old_mapping.write_bytes(prior)
        run("cmake", "--build", mixed, "--target", "mips_scan", "--parallel", "4")
        failure = sp.run([unit], stdout=sp.PIPE, stderr=sp.STDOUT, text=True)
        assert failure.returncode == 1 and "MIPS scan retained stale alias state" in failure.stdout, failure
    finally:
        old_mapping.write_bytes(fixed)
    run("cmake", "--build", mixed, "--target", "mips_scan", "mips_single", "--parallel", "4")
    run("ctest", "--test-dir", mixed, "--output-on-failure", "--no-tests=error",
        "-R", "^unit_mips_(scan|single)$")
    assert not get("git", "-C", source, "diff", "--name-only")
    size = sum(p.stat().st_size for p in folder.rglob("*") if p.is_file() and not p.is_symlink())

(out / "complete.json").write_text(json.dumps(dict(complete=True, source=reference,
    regression=failure.stdout.strip(), rebuilt_tests=2, configs=("mixed-clang", "mips-gcc")), indent=2) + "\n")
(out / "cleanup.json").write_text(json.dumps(dict(removed=not folder.exists(), bytes=size)) + "\n")
