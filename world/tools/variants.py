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


def fields(s,name):
    if 'field' in name or 'addr' in name:
        s=s.replace('	bytes >>= 8 * escaped;\n','')
        s=s.replace('parts->modrm = (uint32_t)(bytes >> 8) & 0xff &','parts->modrm = fields & 0xff &')
        s=s.replace('parts->sib = (uint32_t)(bytes >> 16) & 0xff &','parts->sib = (fields >> 8) & 0xff &')
        i=s.index('	encoding->opcode = escaped ?')
        j=s.index('	encoding->rex =',i)
        s=s[:i]+'''	encoding->opcode = (uint32_t)bytes & (escaped ? 0xffffu : 0xffu);
'''+s[j:]
    if 'single' in name or 'addr' in name:
        s=s.replace('	if (WORD_UNLIKELY(!entry))\n		return NULL;\n','')
    if 'addr' in name:
        a=s.index('	uint64_t address = x86_address')
        b=s.index('	const uint32_t at =',a)
        t=s[a:b]
        s=s[:a]+s[b:]
        i=s.index('	const uint8_t key = x86_row_key')
        s=s[:i]+t+s[i:]
    if 'merge' in name:
        i=s.index('	const uint32_t fields = (uint32_t)(bytes >> (escaped ? 16 : 8));')
        j=s.index(chr(10),i)+1
        s=s[:i]+'''	const uint32_t fields=WORD_CHOICE(escaped) ? (uint32_t)bytes>>16 : (uint32_t)bytes>>8;
'''+s[j:]
    if 'late' in name:
        a=s.index('		const uint64_t where = *address;',s.index('		*address = where + length;'))
        b=s.index('		if (WORD_LIKELY(left >= X86_READ_AHEAD))',a)
        t=s[a:b]
        s=s[:a]+s[b:]
        i=s.index('				x86_put_header(insn, row->id, where,')
        s=s[:i]+t+s[i:]
    if 'inline' in name:
        s=s.replace('	const uint32_t choice = rows[(entry >> 16) + (key & (entry >> 8))];','''	const uint32_t offset = entry >> 16;
	const uint32_t choice = (entry & 0xff00) || offset >= (sizeof(tables->word_rows)/sizeof(tables->word_rows[0])) ?
		rows[offset + (key & (entry >> 8))] : offset;''')
    return s

link('base')
x86=src/'arch/X86'
s=(x86/'X86WordDecode.h').read_text()
c=(x86/'X86WordDecoder.c').read_text()
for name in 'control field late fieldlate fieldsingle addr addrmerge addrlate addrmergelate fieldinline'.split():
    h=fields(s,name)
    assert (s==h)==(name=='control')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',c,h)])
assert (build/'world-base').read_bytes()==(build/'world-control').read_bytes()
