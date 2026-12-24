"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-word")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/word", "-t", "commands", "capstone_static"], text=True).splitlines()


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
    return build / name / "capstone/libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="word"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    root = build / "word"
    line = sp.check_output(["ninja", "-C", root, "-t", "commands", "world"], text=True).splitlines()[-1]
    command = shlex.split(line)
    command = command[command.index("&&") + 1:]
    command = command[:command.index("&&")]
    assert "capstone/libcapstone.a" in command
    command[command.index("capstone/libcapstone.a")] = str(lib.resolve())
    command[command.index("-o") + 1] = str(out.resolve())
    sp.run(command, cwd=root, check=True)
    if name in ("word", "old"):
        assert out.read_bytes() == (build / name / "world").read_bytes()
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        lib.unlink()

link("word")
arch = "arch/X86/X86WordDecoder.c"
def edit(h,c,n):
    if 'reuse' in n:
        # Freeze the slots across output stores, including the stores to cs_insn.
        s='const uint64_t fields[2], '
        a=h.index('const x86_word_row *row,',h.index('X86_FUNCTION(put_strings)'))
        h=h[:a]+s+h[a:]
        a=h.index('const x86_word_row *row,',h.index('X86_FUNCTION(put_detail)'))
        h=h[:a]+s+h[a:]
        h=h.replace('memcpy(slots, row->slot, 16);','memcpy(slots, fields, 16);').replace('memcpy(slots, row->slot, sizeof(slots));','memcpy(slots, fields, sizeof(slots));')
        a=h.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h=h[:a]+'''	uint64_t fields[2];
	memcpy(fields, row->slot, sizeof(fields));
'''+h[a:]
        h=h.replace('(insn->detail, tables, row, code, parts, encoding, disp, number,','(insn->detail, tables, fields, row, code, parts, encoding, disp, number,').replace('(insn, tables, row, parts->word, number,','(insn, tables, fields, row, parts->word, number,')
    if 'lane' in n:
        c=c.replace('vld1_dup_u32(value)', 'vcreate_u32(*value)')
    if 'tail' in n:
        i=h.index("	/* Unused patches")
        k=h.index("	if (writer != X86_NO_SLOTS)",h.index("#define X86_PATCH"))
        h=h[:k]+"""	if (!special)
		memset((char *)(detail->x86.operands + CS_WORD_COPIED_OPERANDS) + 8,
		       0, sizeof(detail->x86.operands) -
		       CS_WORD_COPIED_OPERANDS * sizeof(cs_x86_op) - 8);
"""+h[k:i]+"""	if (!special)
		memset(detail->x86.operands + CS_WORD_COPIED_OPERANDS, 0, 8);
	else """+h[h.index('if (special &&',i):]
    if 'zero' in n:
        # op_str offset 82 from insn: pair-store from a new base with fixed offsets.
        a=h.index('	memset(to + fragment, 0, sizeof(insn->op_str) - fragment);')
        h=h.replace('	memset(to + fragment, 0, sizeof(insn->op_str) - fragment);','''	char *far = (char *)word_opaque(to + fragment);
	memset(far, 0, sizeof(insn->op_str) - fragment);''')
    if 'scalar' in n:
        a=c.index('#if defined(WORD_NEON)',c.index('WORD_INLINE void x86_put_pair'))
        b=c.index('#elif defined(WORD_SSE2)',a)
        c=c[:a]+'''#if defined(WORD_NEON)
	const uint64_t raw = *value;
	const uint64_t pair = (raw & 0xffff) | (raw & 0xffff0000) << 16;
	memcpy(to, &pair, 8);
'''+c[b:]
    return h,c

for name in "control reuse lane tail zero scalar reusetail reusetaillane reusetailzero reusetaillanezero".split():
    c = (src / arch).read_text()
    h = (src / "arch/X86/X86WordDecode.h").read_text()
    h,c = edit(h,c,name)
    obj=compile_one(name,arch,c,h)
    link(name,[obj])
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",obj],stdout=f,check=True)
