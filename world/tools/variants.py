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
    if objects:
        lib.unlink()


def part(s, a, b):
    start = s.index(a)
    return s[start:s.index(b, start)]


def probe(s, old, name):
    if "addr" in name:
        s = s.replace("\tuint64_t address = x86_address(modrms, sibs, fields);",
                      part(old, "\tconst uint64_t short_address =", "\taddress = WORD_CHOICE(entry"))
    if "tail" in name:
        s = s.replace(part(s, "\t/* Clear the fixed tail", "\tif (special) {"), "")
        mark = "\tif (!special)\n\t\treturn;"
        s = s.replace(part(s, "\tconst unsigned spare =", mark),
                      part(old, "\t/* Unused patches target", mark))
    if "modrm" in name:
        mark = "\tif (special && row->control & X86_CONTROL_OFFSET)"
        s = s.replace(part(s, "\t/* A nonempty address", mark),
                      part(old, "\t/* The parts of the encoding.", mark))
    if "merge" in name:
        begin = s.index("const uint32_t plan =", s.index("X86_FUNCTION(vex_scan)"))
        s = s[:begin] + """const uint32_t plan = x86_scan64.vex[header | opcode << 5 | memory << 4];
    const uint32_t tail = x86_scan32.address_length[fields >> 16 & 2047];
    const uint32_t invalid = (plan >> 4) & ((fields & 0x78) != 0x78);
    *id = WORD_CHOICE(invalid) ? 0 : plan >> 5;
    return 3 + three + (plan & 1) + ((plan >> 1) & tail);""" + s[s.index("\n}", begin):]
    if "early" in name:
        first = s.index("\t\t\tx86_write_header(insn, id, where, length, at, masked);")
        mid = s.index("\t\t\t*code = at + length;", first)
        last = s.index("\t\t\treturn true;", mid)
        s = s[:first] + s[mid:last] + s[first:mid] + s[last:]
    if "fast" in name:
        start = s.index("\t\tconst uint32_t root =", s.index("const unsigned base =", s.index("X86_FUNCTION(scan)")))
        end = s.index("\t\tconst uint32_t tail = lengths", start)
        s = s[:start] + """        uint32_t plan, modrm;
        if (WORD_UNLIKELY(escaped)) {
            plan = plans[base + 256 + ((bytes >> 8) & 255)];
            modrm = bytes >> 16;
        } else {
            plan = plans[base + (bytes & 255)];
            modrm = bytes >> 8;
        }
""" + s[end:]
    return s


if __name__ == "__main__":
    for name in ["base", "parent", "arm"]:
        link(name)
    objs = []
    for name, obj in [("mapping", "ARMMapping.c.o"), ("printer", "ARMInstPrinter.c.o")]:
        p = build / obj
        p.write_bytes(get("arm", obj))
        assert p.read_bytes() != get("base", obj)
        objs.append(p)
        link(name, [p])
    link("both", objs)
    assert (build / "world-both").read_bytes() == (build / "world-arm").read_bytes()
    cs = (src / "cs.c").read_text()
    key = "\tmap_insn_id(handle, insn, mci.Opcode);"
    assert cs.count(key) == 1
    cs = cs.replace(key, "\tif (!constructed || handle->arch == CS_ARCH_RISCV)\n\t" + key)
    link("nomap", [compile_one("nomap", "cs.c", cs)], "arm")
    x86 = src / "arch/X86"
    old = Path("capstone-parent/arch/X86")
    s = (x86 / "X86WordDecode.h").read_text()
    orig = (old / "X86WordDecode.h").read_text()
    c = (x86 / "X86WordDecoder.c").read_text()
    inc = "X86GenWordScan.inc"
    new_table = (x86 / inc).read_text()
    old_table = (old / inc).read_text()
    vex = lambda t: part(t, "/* vex */", "}")
    merged = new_table.replace(vex(new_table), vex(old_table))
    for name in ["control", "addr", "tail", "addrtail", "modrm", "merge", "early", "mergeearly", "fast", "mergefast"]:
        header = probe(s, orig, name)
        assert (header == s) == (name == "control")
        if "merge" in name:
            (build / name).mkdir(exist_ok=True)
            (build / name / inc).write_text(merged)
        obj = compile_one(name, "arch/X86/X86WordDecoder.c", c, header)
        link(name, [obj])
    assert (build / "world-base").read_bytes() == (build / "world-control").read_bytes()
