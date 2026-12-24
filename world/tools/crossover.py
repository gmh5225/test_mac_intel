"""Measure the effect of changing unrelated backends in an otherwise identical executable."""
import hashlib
import json
import shlex
import subprocess as sp
from pathlib import Path
from statistics import median


out = Path("evidence/crossover")
out.mkdir(exist_ok=True)
build = Path("build")
modules = ("X86WordDecoder.c.o", "RISCVInstPrinter.c.o")


def checked(*args, cwd=None):
    return sp.check_output(args, cwd=cwd, text=True).strip()


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def manifest(name):
    root = build / name
    archive = root / "capstone/libcapstone.a"
    members = checked("ar", "t", archive).splitlines()
    assert all(m == Path(m).name and m not in ("", ".", "..") for m in members)
    assert len(set(members)) == len(members)
    dst = root / "inspect"
    dst.mkdir(exist_ok=True)
    sp.run(["ar", "x", archive.resolve()], cwd=dst, check=True)
    return {m: digest(dst / m) for m in members}


def symbols(exe, tag):
    lines = checked("nm", "-n", "-S", "--defined-only", exe).splitlines()
    # Keep only addresses and sizes, not linked binaries.
    relevant = ("arm", "ppc", "thumb", "x32_", "x64_", "cs_disasm", "mcinst",
                "riscv", "directinstruction", "getinstruction", "decodeinstruction")
    rows = [s for s in lines if s.split()[-1].lower().startswith(relevant)]
    (out / (tag + ".map")).write_text("\n".join(rows) + "\n")


def relink(tag, objects):
    root = build / "prev"
    exe = Path("../world-" + tag)
    archive = Path("capstone/libcapstone.a")
    # Keep the basename matched by the existing linker script.
    new = Path("cross-" + tag) / "libcapstone.a"
    (root / new.parent).mkdir(exist_ok=True)
    (root / new).write_bytes((root / archive).read_bytes())
    if objects:
        sp.run(["ar", "rsD", new, *[Path("../word/inspect") / m for m in objects]],
               cwd=root, check=True)
    assert checked("ar", "t", new, cwd=root) == checked("ar", "t", archive, cwd=root)
    for m in modules:
        found = sp.check_output(["ar", "p", new, m], cwd=root)
        assert hashlib.sha256(found).hexdigest() == (right if m in objects else left)[m]
    raw = checked("ninja", "-C", root, "-t", "commands", "world").splitlines()[-1]
    cmd = shlex.split(raw)
    cmd = cmd[cmd.index("&&") + 1:]
    cmd = cmd[:cmd.index("&&")]
    assert cmd[cmd.index("-o") + 1] == "world" and str(archive) in cmd
    cmd[cmd.index("-o") + 1] = str(exe)
    cmd = [str(new) if arg == str(archive) else arg for arg in cmd]
    sp.run(cmd, cwd=root, check=True)
    (root / new).unlink()


def sample(tag, arch, mode, path, reps):
    return json.loads(checked(build / ("world-" + tag), "capstone", arch, mode, str(reps), path))


def race(arch, name, mode):
    path = Path("samples") / (name + ".text")
    runs = {tag: [] for tag in tags}
    warm = {tag: sample(tag, arch, mode, path, 0) for tag in tags}
    meta = lambda r: tuple(r[k] for k in ("bytes", "ok", "bad", "sum"))
    expected = meta(warm["prev"])
    assert all(meta(v) == expected for v in warm.values())
    for pair in range(2 * len(tags)):
        pos = pair // 2
        order = tags[pos:] + tags[:pos]
        for tag in order[::1 if pair % 2 == 0 else -1]:
            row = sample(tag, arch, mode, path, warm[tag]["repeats"])
            assert meta(row) == expected
            runs[tag].append(row)
    (out / (name + "-" + mode + ".json")).write_text(json.dumps(runs) + "\n")
    print(name, mode, {k: median(q["ns_per_insn"] for q in v) for k, v in runs.items()},
          flush=True)


left, right = manifest("prev"), manifest("word")
changes = sorted(k for k in left if left[k] != right.get(k))
(out / "objects.json").write_text(json.dumps({"prev": left, "word": right,
                                              "changes": changes}, indent=2) + "\n")
print("Crossed archive member differences:", changes, flush=True)
assert list(left) == list(right) and set(modules).issubset(changes)
tags = ["prev", "control", "x86", "rv", "word"]
relink("control", [])
relink("x86", modules[:1])
relink("rv", modules[1:])
relink("both", modules)
hashes = {}
for tag in tags + ["both"]:
    binary = build / ("world-" + tag)
    hashes[tag] = digest(binary)
    symbols(binary, tag)
(out / "files.json").write_text(json.dumps(hashes, indent=2) + "\n")
assert hashes["control"] == hashes["prev"]
if hashes["both"] != hashes["word"]:
    # A third object or link input changed. Measure it separately, never
    # attribute its difference to a changed decoder or register printer.
    tags.insert(-1, "both")
for arch, name, modes in [
    ("x32", "putty-pe32", ["scan", "detail"]),
    ("x32", "i386-bash", ["scan"]),
    ("x64", "simd64-synthetic", ["scan", "detail"]),
    ("t32", "armhf-bash", ["scan", "format", "detail"]),
    ("a32", "armel-bash", ["scan", "detail"]),
    ("ppc", "ppc64el-bash", ["scan", "detail"]),
    ("rv64", "riscv64-bash", ["scan", "format", "detail"]),
    ("a64", "arm64-bash", ["scan"]),
]:
    for mode in modes:
        race(arch, name, mode)
