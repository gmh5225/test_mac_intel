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


def apply(h,c,n):
    if 'skip' in n:
        i=h.index('\tuint64_t patches[2]')
        j=h.index('#undef X86_PATCH',i)+len('#undef X86_PATCH')
        cond='record->value[0].offset != 376 || record->value[1].offset != 376 || record->value[2].offset != 376 || record->value[3].offset != 376'
        if 'mask' in n:
            cond='row->slot[0].mask | row->slot[1].mask | row->slot[2].mask | row->slot[3].mask'
        h=h[:i]+'\tif (special || ('+cond+')) {\n'+h[i:j]+'\n\t}'+h[j:]
    if 'short' in n:
        j=h.index('\tto = word_put_text(to, texts, x86_entry((uint32_t)slots[1], word));')
        h=h[:j]+'''	if (!slots[1]) {
            to = X86_FUNCTION(put_number)(to, number, (uint32_t)(row->control >> X86_CONTROL_STYLE), absolute);
            memset(to,0,fragment);
            return;
        }
'''+h[j:]
    if 'plain' in n:
        i=h.index('\tto = word_put_text(to, texts, x86_entry((uint32_t)slots[0], word));')
        j=h.index('\tto = X86_FUNCTION(put_number)(',i)
        h=h[:i]+'''	if (slots[0] | slots[1]) {
'''+h[i:j]+'''	}
'''+h[j:]
    if 'start' in n:
        h=h.replace('uint32_t modrm_at = X86_ADDRESS_LENGTH(parts->address) ?\n\t\t\t\t    parts->opcode_at + 1 :\n\t\t\t\t    0,','uint32_t modrm_at = (parts->opcode_at + 1) & (0u - (X86_ADDRESS_LENGTH(parts->address) != 0)),')
    if 'bzhi' in n:
        c=c.replace('(__mmask16)((1u << size) - 1)','(__mmask16)_bzhi_u32(~0u, size)')
    if 'late' in n:
        h=h.replace('const uint64_t where = *address; '+chr(92)+'\n\t\tconst struct X86_TABLES *tables = X86_FUNCTION(tables)();', 'const struct X86_TABLES *tables = X86_FUNCTION(tables)();')
        h=h.replace('\t\t\tx86_write_header(insn, id, where, length, at, masked);','\t\t\tconst uint64_t where = *address; '+chr(92)+'\n\t\t\tx86_write_header(insn, id, where, length, at, masked);')
        h=h.replace('\t\tif (WORD_LIKELY(left >= X86_READ_AHEAD)) {','\t\tconst uint64_t where = *address; '+chr(92)+'\n\t\tif (WORD_LIKELY(left >= X86_READ_AHEAD)) {')
    if 'single' in n:
        h=h.replace('id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];','id = plan >> 16; if (WORD_UNLIKELY(plan & 0xff00)) id = ids[id + (modrm & 255)];')
    if 'dual' in n:
        a=h.index('		const uint32_t root =',h.index('const unsigned base =',h.index('X86_FUNCTION(scan)')))
        b=h.index('		const uint32_t tail = lengths',a)
        h=h[:a]+'''		const uint32_t one = (uint32_t)(bytes >> 8);
		const uint32_t two = (uint32_t)(bytes >> 16);
		const uint32_t a = plans[base + (bytes & 255)];
		const uint32_t b = plans[base + 256 + (one & 255)];
		const uint32_t plan = WORD_CHOICE(escaped) ? b : a;
		const uint32_t modrm = WORD_CHOICE(escaped) ? two : one;
'''+h[b:]
    if 'form' in n:
        a=h.index('\tconst uint32_t bits = x86_scan64.vex_shape')
        b=h.index('\n}',a)
        h=h[:a]+'''	const uint32_t map = header >> 13;
        if (WORD_LIKELY(map || opcode != 0x77))
            return 3 + three + tail + (map ? map-1 : (opcode==0x70 || (opcode-0xc4)<3));
        return 3 + three;'''+h[b:]
    if 'index' in n:
        h=h.replace('header | opcode << 5 | memory << 4','header | opcode << 4 | memory << 12')
    return h,c


if __name__ == "__main__":
    for name in ["base", "parent"]:
        link(name)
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
    for name in ["control", "addr", "tail", "addrtail", "addrtailmodrm", "skipmask", "short", "skipmaskshort", "plain", "merge", "early", "mergeearly", "fast", "mergefast", "late", "bzhi", "fastlate", "fastbzhi", "dual", "single", "form", "mergefastlate"]:
        header, source = apply(probe(s, orig, name), c, name)
        assert (header == s and c == source) == (name == "control")
        if "merge" in name:
            (build / name).mkdir(exist_ok=True)
            (build / name / inc).write_text(merged)
        obj = compile_one(name, "arch/X86/X86WordDecoder.c", source, header)
        link(name, [obj])
    assert (build / "world-base").read_bytes() == (build / "world-control").read_bytes()
