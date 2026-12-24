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



def change(s,n):
 if 'nomap' in n:
    key='\tmap_insn_id(handle, insn, mci.Opcode);'
    s=s.replace(key,'''#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS
	if (!constructed || handle->arch == CS_ARCH_RISCV)
#endif
	'''+key)
 if 'split' in n:
    s=s.replace('defined(CAPSTONE_SPLIT_ALIAS_TEXT) || defined(X86_MIXED_PUBLIC_ITER_ROUTE)','defined(CAPSTONE_SPLIT_ALIAS_TEXT) || defined(X86_MIXED_PUBLIC_ITER_ROUTE) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)')
 if 'copy' in n:
    i=s.index('		for (off = 0; operands[off]')
    j=s.index('\n\t}',i)
    s=s[:i]+'''		const size_t n = strlen(operands);
		memcpy(insn->op_str, operands, MIN(n, sizeof(insn->op_str)-1));'''+s[j:]
 if 'local' in n:
    i=s.index('		const bool private_stream =\n#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS')
    s=s[:i]+s[i:].replace('ss.prefixed_by_markup = false;\n			} else\n				SStream_Init(&ss);\n			SStream_opt_unum(&ss, handle->imm_unsigned);','ss.prefixed_by_markup = false;\n				ss.unsigned_num = handle->imm_unsigned;\n			} else {\n				SStream_Init(&ss);\n				SStream_opt_unum(&ss, handle->imm_unsigned);\n			}')
 return s

def cut(s,name):
    if 'lean' in name:
        i=s.index('\tX86_PATCH(2, x86_put_pair);')
        j=s.index('#undef X86_PATCH',i)
        s=s[:i]+'''	if (special || slots[1]) {
			X86_PATCH(2, x86_put_pair);
			X86_PATCH(3, x86_put_signed);
		}
'''+s[j:]
        i=s.index('\tto = word_put_text(to, texts, x86_entry((uint32_t)slots[1], word));')
        j=s.index('	memset(to, 0, fragment);',i)
        t=s[s.index('	to = X86_FUNCTION(put_number)(',i):s.index('	to = word_put_text(to, texts,\n',i)]
        s=s[:i]+'	if (!slots[1]) {\n'+t+'	} else {\n'+s[i:j]+'	}\n'+s[j:]
    if 'reg' in name:
        s=s.replace('uint64_t number, uint64_t next, bool special)','uint64_t number, uint64_t next, bool special, bool compact)')
        s=s.replace('uint32_t absolute)\n{\n	const cs_word_text', 'uint32_t absolute, bool compact)\n{\n	const cs_word_text')
        j=s.index('	to = word_put_text(to, texts, x86_entry((uint32_t)slots[1], word));')
        k=s.index('	memset(to, 0, fragment);',j)
        s=s[:j]+'''	if (compact) {
            to = x86_put_number(to, number,(uint32_t)(row->control >> X86_CONTROL_STYLE));
        } else {
'''+s[j:k]+'''	}
'''+s[k:]
        s=s.replace('	X86_PATCH(2, x86_put_pair);\n	X86_PATCH(3, x86_put_signed);','	if (!compact) {\n		X86_PATCH(2, x86_put_pair);\n		X86_PATCH(3, x86_put_signed);\n	}')
        s=s.replace('uint32_t absolute)','uint32_t absolute)')
        i=s.index('	const uint64_t control = row->control;',s.index('WORD_INLINE void X86_FUNCTION(emit)'))
        j=s.index('/* Everything the common',i)
        s=s[:i]+'''	uint64_t last;
	memcpy(&last,&row->slot[2],8);
	const bool compact = !special && !(parts->word & (1u<<X86_WORD_MEMORY)) && !last;
'''+s[i:j].replace('next, special);','next, special,compact);').replace('X86_FUNCTION(is_absolute)(parts));','X86_FUNCTION(is_absolute)(parts),compact);')+s[j:]
    if 'fixed' in name or 'tight' in name:
        s=s.replace('uint64_t number, uint64_t next, bool special)','uint64_t number, uint64_t next, bool special, bool compact)')
        s=s.replace('uint32_t absolute)\n{\n	const cs_word_text', 'uint32_t absolute, bool compact)\n{\n	const cs_word_text')
        i=s.index('	to = word_put_text(to, texts, x86_entry((uint32_t)slots[0], word));')
        j=s.index('	memset(to, 0, fragment);',i)
        if 'tight' in name:
            extra='''	to = word_put_text(to,texts,x86_entry((uint32_t)slots[0],word));
	to = x86_put_wide(to, wides+x86_entry((uint32_t)(slots[0]>>32),word));
	to = x86_put_number(to, number,(uint32_t)(row->control >> X86_CONTROL_STYLE));'''
            test='!(parts.word & (1u<<X86_WORD_MEMORY)) && !last'
        else:
            extra='''	to = word_put_text(to,texts,x86_entry((uint32_t)slots[0],word));
	to = x86_put_wide(to, wides+row->slot[1].base);
	to = word_put_text(to,texts,row->slot[2].base);
	to = x86_put_number(to, number,(uint32_t)(row->control >> X86_CONTROL_STYLE));
	to = word_put_text(to,texts,row->slot[3].base);'''
            test='!X86_ADDRESS_LENGTH(parts.address)'
        s=s[:i]+'''	if (compact) {
'''+extra+'''
	} else {
'''+s[i:j]+'''	}
'''+s[j:]
        s=s.replace('if (parts->has_sib) {','if (!compact && parts->has_sib) {').replace('disp_size = X86_ADDRESS_DISP(parts->address);','disp_size = compact?0:X86_ADDRESS_DISP(parts->address);')
        s=s.replace('	X86_PATCH(2, x86_put_pair);\n	X86_PATCH(3, x86_put_signed);','	if (!compact) {\n		X86_PATCH(2, x86_put_pair);\n		X86_PATCH(3, x86_put_signed);\n	}')
        if 'fixed' in name:
            s=s.replace('	X86_PATCH(0, x86_put_pair);\n	X86_PATCH(1, x86_put_pair);','	if (!compact || X86_WIDE) X86_PATCH(0, x86_put_pair);\n	if (!compact) X86_PATCH(1, x86_put_pair);')
        i=s.index('	const uint64_t control = row->control;',s.index('WORD_INLINE void X86_FUNCTION(emit)'))
        j=s.index('/* Everything the common',i)
        t=s[i:j].replace('next, special);','next, special,compact);').replace('X86_FUNCTION(is_absolute)(parts));','X86_FUNCTION(is_absolute)(parts),compact);').replace('const int64_t disp = x86_displacement','const int64_t disp = compact ? 0:x86_displacement')
        s=s[:i]+t+s[j:]
        s=s.replace('enum x86_output output, bool special)\n{','enum x86_output output, bool special, bool compact)\n{')
        s=s.replace('address, row, output, true);','address, row, output, true, false);')
        k=s.index('				X86_FUNCTION(emit) ')
        j=s.index('				return true;',k)
        part=s[k:j]
        def macro(txt):return txt.replace('\n',' '+chr(92)+'\n')
        pt=macro('''				uint64_t last; memcpy(&last,&row->slot[2],8);
'''if 'tight'in name else '')
        s=s[:k]+pt+macro('				if (output==X86_DETAIL && '+test+') {\n')+part.replace('output, false);','output, false,true);')+macro('				} else {\n')+part.replace('output, false);','output, false,false);')+macro('				}\n')+s[j:]
    return s


if __name__ == "__main__":
    for name in ["base", "parent", "arm"]:
        link(name)
    cs = (src / "cs.c").read_text()
    for k in ["split", "nomap", "nomapsplitlocal"]:
        link(k, [compile_one(k, "cs.c", change(cs, k))], "arm")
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
    for name in ["control", "addr", "tail", "addrtail", "addrtailmodrm", "tight", "fixed", "lean", "reg", "tighttail", "fixedtail", "merge", "early", "mergeearly", "fast", "mergefast", "late", "bzhi", "fastlate", "fastbzhi", "dual", "single", "form", "mergefastlate"]:
        header, source = apply(probe(s, orig, name), c, name)
        header = cut(header, name) if name in ["lean", "reg", "tight", "fixed", "tighttail", "fixedtail"] else header
        assert (header == s and c == source) == (name == "control")
        if "merge" in name:
            (build / name).mkdir(exist_ok=True)
            (build / name / inc).write_text(merged)
        obj = compile_one(name, "arch/X86/X86WordDecoder.c", source, header)
        link(name, [obj])
    assert (build / "world-base").read_bytes() == (build / "world-control").read_bytes()
