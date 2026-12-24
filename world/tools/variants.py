"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-base")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/base", "-t", "commands", "capstone_static"], text=True).splitlines()


def compile_one(name, path, data, header=None):
    folder = build / name
    folder.mkdir(exist_ok=True)
    cmd = next(shlex.split(line) for line in cmds if line.endswith("/" + path))
    trial = folder / Path(path).name
    trial.write_text(data)
    if header:
        (folder / "X86WordDecode.h").write_text(header)
    obj = folder / (trial.name + ".o")
    sp.run(cmd[:cmd.index("-MD")] + ["-I" + str((src / path).parent), "-I" + str(src),
           "-c", trial, "-o", obj], check=True)
    return obj


def archive(name):
    return build / name / "libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="base"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    sp.run(["clang++-18", build / "client.o", lib, "-o", out], check=True)
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if name in ("both", "mixed"):
        test = build / ("check-" + name)
        sp.run(["clang-18", "-O2", "-DNDEBUG", "-Icapstone-base/include", "bench/records.c", lib, "-lcrypto", "-o", test], check=True)
        for target in ("arm64", "armhf", "armel", "ppc64el"):
            result = sp.check_output([test, target, f"samples/{target}-bash.text"])
            assert result in (asm / "records-base.txt").read_bytes()
    if objects:
        lib.unlink()



link("base")
link("old")
old = Path("capstone-old")


def obj(name):
    return next(Path("build/old").rglob(name + ".c.o"))


link("core", [obj("cs")])
link("arm", [obj("ARMMapping"), obj("ARMInstPrinter")])
link("x86", [obj("X86WordDecoder")])
link("prior", [obj(n) for n in ("cs", "ARMMapping", "ARMInstPrinter", "X86WordDecoder")])
assert (build/"world-old").read_bytes() == (build/"world-prior").read_bytes()


def changed(name, arch, tie=False, slot=False, alias=False):
    key = "ppc" if arch == "PPC" else arch.lower()
    root = "PowerPC" if arch == "PPC" else arch
    path = f"arch/{root}/{arch}Mapping.c"
    body = (src/path).read_text()
    if tie or slot:
        # Use a copy of the shared definitions, keeping their guards in place.
        mapping = (src/"Mapping.h").read_text()
        if tie:
            marker = "if (MCInst_opIsTied(MI, OpNum) || MCInst_opIsTying(MI, OpNum)) {"
            assert mapping.count(marker) == 1
            mapping = mapping.replace(marker, "if (!MI->tied_op_idx_size) return access; " + marker)
        if slot:
            mc = (src/"Mapping.c").read_text()
            define = mc[mc.index("#define DEFINE_get_detail_op("):mc.index("DEFINE_get_detail_op(arm,")]
            define = define.replace("cs_##arch##_op *ARCH##_get_detail_op", "static inline cs_##arch##_op *ARCH##_get_detail_op")
            mapping = mapping.replace(f"DECL_get_detail_op({key}, {arch});", define + f"DEFINE_get_detail_op({key}, {arch}, {arch.upper()});")
        folder = build / name
        folder.mkdir(exist_ok=True)
        header = folder / (arch + "MappingPrivate.h")
        header.write_text(mapping)
        body = body.replace('#include "../../Mapping.h"', '#include "' + header.name + '"')
    if alias:
        body = "#define CAPSTONE_ARM_INLINE_ALIAS_DETAILS" + chr(10) + body
    out = [compile_one(name, path, body)]
    if arch == "AArch64":
        path = "arch/AArch64/AArch64InstPrinter.c"
        text = (src/path).read_text()
        if alias:
            text = "#define CAPSTONE_ARM_INLINE_ALIAS_DETAILS" + chr(10) + text
        out.append(compile_one(name, path, text))
    return out


for name in ("control", "tie", "slot", "alias", "pair", "both", "mixed"):
    objects = changed(name, "AArch64", name in ("tie", "pair", "both", "mixed"),
                      name in ("slot", "pair", "both", "mixed"), name in ("alias", "both", "mixed"))
    if name == "mixed":
        for arch in ("ARM", "PPC"):
            objects += changed(name, arch, True, True)
    link(name, objects)
    if name == "both":
        link("priorboth", [obj(n) for n in ("cs", "ARMMapping", "ARMInstPrinter", "X86WordDecoder")] + objects)
assert (build/"world-control").read_bytes() == (build/"world-base").read_bytes()
