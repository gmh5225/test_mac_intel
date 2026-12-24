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


from pathlib import Path
from pathlib import Path
def fast(src,k):
    a=src/'arch/X86'
    c=(a/'X86WordDecoder.c').read_text()
    h=(a/'X86WordDecode.h').read_text()
    e=(a/'X86PlainEvexOutput.c').read_text()
    if 'tokens' in k:
        table=(a/'X86GenVectorOutput.inc').read_text().split('#ifdef X86_VECTOR_REGISTER_TOKENS')[1].split('#endif')[0]
        e=e.replace('#include "X86VectorRegisterOutput.h"','#define X86_VECTOR_REGISTER_TOKENS\n'+table+'\n#include "X86VectorRegisterOutput.h"')
    if 'early' in k:
        c=c.replace('#include "X86OutputOptions.h"','#include "X86OutputOptions.h"\nCAPSTONE_INTERNAL bool X86_writePlainEvexRegisters(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *);')
        i=h.index('#ifdef CS_X86_WORD_EVEX',h.index('X86_FUNCTION(rare)'))
        h=h[:i]+'''		if (output == X86_DETAIL && size >= 6 && code[5] >= 0xc0) {
			uint16_t length;
			if (X86_writePlainEvexRegisters((cs_struct *)(uintptr_t)ud, code, size, insn, &length)) {
				insn->address = address;
				return true;
			}
		}
'''+h[i:]
        h=h.replace('X86_FUNCTION(rare)(cs_insn *insn,','X86_FUNCTION(rare)(csh ud, cs_insn *insn,').replace('X86_FUNCTION(rare)(insn, *code,','X86_FUNCTION(rare)(ud, insn, *code,')
    return h,c,e

link('base')
for name in ['control','tokens','early','earlytokens']:
    h,c,e=fast(src,name)
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',c,h),
               compile_one(name,'arch/X86/X86PlainEvexOutput.c',e)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
