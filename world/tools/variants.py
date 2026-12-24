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
lane = '#if defined(WORD_NEON) && !defined(__AARCH64EB__)\n\t/* Emit complete register pairs instead of patching partially\n\t * cleared spans. No unaligned scalar accesses to the template. */\n\tif (!block && read_end == 8 && writes == 40 && write_end == 50 &&\n\t    groups == 136 && group_end == 144 && count == 153 &&\n\t    end == 155 && offsetof(cs_detail, x86) == 160) {\n\t\tconst uint8x8_t zeros = vdup_n_u8(0);\n\t\tconst uint8x16_t empty = vdupq_n_u8(0);\n\t\tconst uint8x16_t read =\n\t\t\tvcombine_u8(vld1_u8((const uint8_t *)record->regs_read), zeros);\n\t\tconst uint8x16_t head = vcombine_u8(zeros, vld1_u8((const uint8_t *)in +\n\t\t\t\t\toffsetof(cs_word_detail, regs_read_count)));\n\t\tconst uint16x8_t last =\n\t\t\tvsetq_lane_u16(record->regs_write[3], vdupq_n_u16(0), 0);\n\t\tconst uint8x16_t group = vcombine_u8(zeros, vld1_u8((const uint8_t *)in +\n\t\t\t\t\toffsetof(cs_word_detail, regs_write_count)));\n\t\tuint16_t pair;\n\t\tmemcpy(&pair, in + offsetof(cs_word_detail, groups_count), sizeof(pair));\n\t\tconst uint64x2_t tail = vsetq_lane_u64((uint64_t)pair << 8, vdupq_n_u64(0), 1);\n\t\tuint8_t *p = (uint8_t *)out;\n\t\tvst1q_u8(p, read);\n\t\tvst1q_u8(p + 16, empty);\n\t\tvst1q_u8(p + 32, head);\n\t\tvst1q_u8(p + 48, vreinterpretq_u8_u16(last));\n\t\tvst1q_u8(p + 64, empty);\n\t\tvst1q_u8(p + 80, empty);\n\t\tvst1q_u8(p + 96, empty);\n\t\tvst1q_u8(p + 112, empty);\n\t\tvst1q_u8(p + 128, group);\n\t\tvst1q_u8(p + 144, vreinterpretq_u8_u64(tail));\n\t\treturn;\n\t}\n#endif\n'
for name in "control head clear flat headclear headflat early all".split():
    c = (src / arch).read_text().replace('#include "../../WordTemplateOutput.h"', '#include "WordTemplateOutput.h"')
    w = (src / "WordTemplateOutput.h").read_text()
    h = (src / "arch/X86/X86WordDecode.h").read_text()
    if "head" in name or name=="all":
        i=w.index("	/* A contiguous clear")
        w=w[:i]+lane+w[i:]
    if "clear" in name or name=="all":
        h=h.replace("memset(detail->x86.operands + CS_WORD_COPIED_OPERANDS,", "__builtin_memset_inline(detail->x86.operands + CS_WORD_COPIED_OPERANDS,")
    if "flat" in name or name=="all":
        h=h.replace("#ifdef X86_WORD_WIDE_DETAIL","#if 1",1)
    if name=="early":
        i=h.index("	/* Unused patches")
        j=h.index("	if (!special)",i)
        k=h.index("	if (writer != X86_NO_SLOTS)",h.index("#define X86_PATCH"))
        # Non-general writers always patch within the copied lanes or at
        # the first 8 bytes of the spare, so leave that store after patches.
        h=h[:k]+"""	if (!special)
		memset((char *)(detail->x86.operands + CS_WORD_COPIED_OPERANDS) + 8,
		       0, sizeof(detail->x86.operands) -
		       CS_WORD_COPIED_OPERANDS * sizeof(cs_x86_op) - 8);
"""+h[k:i]+"""	if (!special)
		memset(detail->x86.operands + CS_WORD_COPIED_OPERANDS, 0, 8);
	else """+h[h.index('if (special &&',i):]
    (build / name).mkdir(exist_ok=True)
    (build / name / "WordTemplateOutput.h").write_text(w)
    obj=compile_one(name,arch,c,h)
    link(name,[obj])
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",obj],stdout=f,check=True)
