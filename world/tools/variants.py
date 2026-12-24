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
    return build / name / "capstone/libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="base"):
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
    root = build / "base"
    line = sp.check_output(["ninja", "-C", root, "-t", "commands", "world"], text=True).splitlines()[-1]
    command = shlex.split(line)
    command = command[command.index("&&") + 1:]
    command = command[:command.index("&&")]
    assert "capstone/libcapstone.a" in command
    command[command.index("capstone/libcapstone.a")] = str(lib.resolve())
    command[command.index("-o") + 1] = str(out.resolve())
    sp.run(command, cwd=root, check=True)
    if name in ("base", "old"):
        assert out.read_bytes() == (build / name / "world").read_bytes()
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        test = build / ("check-" + name)
        sp.run(["clang-18", "-O2", "-DNDEBUG", "-Icapstone-base/include", "bench/records.c", lib, "-lcrypto", "-o", test], check=True)
        for target in ("arm64", "armhf", "armel", "ppc64el", "riscv64"):
            result = sp.check_output([test, target, f"samples/{target}-bash.text"])
            assert result in (asm / "records-base.txt").read_bytes()
    if objects:
        lib.unlink()



link("base")
link("old")
old = Path("capstone-old")


def obj(name):
    return next(Path("build/old").rglob(name + ".c.o"))



# Establish exactly what changed, then restore only that object.
objects = sp.check_output(["ar","t",archive("base")],text=True).splitlines()
assert len(objects)==len(set(objects))
different=[n for n in objects if get("base",n)!=get("old",n)]
print("Objects differing:",different,flush=True)
(asm/"changed.txt").write_text("\n".join(different)+"\n")
assert different == ["X86WordDecoder.c.o"]
link("x86", [obj("X86WordDecoder")])
assert (build/"world-old").read_bytes() == (build/"world-x86").read_bytes()

splith="/* The built-in stream starts with two initialized blocks. Only bytes up to\n * the first terminator are visible, even after rewriting register aliases. */\n#include <arm_neon.h>\nstatic inline unsigned text_run(uint8x16_t ends)\n{\n    uint64_t bits = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(ends),4)),0);\n    return bits ? (unsigned)__builtin_ctzll(bits) / 4 : 16;\n}\nstatic inline bool split_small(cs_insn *insn,const char *text)\n{\n    static const uint8x16_t idx = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};\n    const uint8x16_t m = vld1q_u8((const uint8_t *)text);\n    const uint8x16_t sep=vorrq_u8(vceqq_u8(m,vdupq_n_u8(' ')),vceqq_u8(m,vdupq_n_u8('\\t')));\n    unsigned n=text_run(vorrq_u8(sep,vceqzq_u8(m)));\n    if (n==16 || text[n]==0 || text[n+1]==' ' || text[n+1]=='\\t')\n        return false;\n    const uint8x16_t op=vld1q_u8((const uint8_t *)text+n+1);\n    unsigned len=text_run(vceqzq_u8(op));\n    if (len==16)\n        return false;\n    const uint8x16_t name=vbslq_u8(vceqq_u8(m,vdupq_n_u8('|')),vdupq_n_u8(' '),m);\n    vst1q_u8((uint8_t *)insn->mnemonic,vandq_u8(name,vcltq_u8(idx,vdupq_n_u8(n))));\n    memset(insn->mnemonic+16,0,sizeof(insn->mnemonic)-16);\n    vst1q_u8((uint8_t *)insn->op_str,vandq_u8(op,vcltq_u8(idx,vdupq_n_u8(len))));\n    memset(insn->op_str+16,0,sizeof(insn->op_str)-16);\n    return true;\n}\n"
def fast_split(name):
    s=(src/"cs.c").read_text()
    if "guard" in name:
        code=(src/"MCInstStorage.c").read_text().split('#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS')[1].split('#endif')[0]
        code=code.replace('#include "arch/PowerPC/PPCMapping.h"', '#define set_mem_access cs_trial_ppc_mem\n#include "arch/PowerPC/PPCMapping.h"\n#undef set_mem_access')
        code=code.replace("CAPSTONE_INTERNAL bool MCInst_UsesConstructedOperands","static inline bool live_operands")
        s=s.replace("MCInst_UsesConstructedOperands(handle)","live_operands(handle)")
        s=s.replace('#include "cs_disasm_internal.h"','#include "cs_disasm_internal.h"\n'+code)
    if "split" in name or "wide" in name or "long" in name:
        fast=splith
        if "long" in name:
            fast=fast.replace('if (len==16)\n        return false;', 'if (len==16) len=MIN(strlen(text+n+1),sizeof(insn->op_str)-1);')
            fast=fast.replace('    return true;', '''    if (len>16) {
        const char *tail=text+n+1+16;
        memcpy(insn->op_str+16,tail,len-16);
    }
    return true;''')
        if 'wide' in name:
            fast=fast.replace('if (len==16)\n        return false;', '''const uint8x16_t second=vld1q_u8((const uint8_t *)text+n+17);
    const unsigned extra=text_run(vceqzq_u8(second));
    if (len==16 && extra==16) return false;''')
            fast=fast.replace('    memset(insn->op_str+16,0,sizeof(insn->op_str)-16);', '''    vst1q_u8((uint8_t *)insn->op_str+16,vandq_u8(second,vcltq_u8(idx,vdupq_n_u8(len==16?extra:0))));
    memset(insn->op_str+32,0,sizeof(insn->op_str)-32);''')
        if 'simple' in name:
            fast=fast.replace("const uint8x16_t sep=vorrq_u8(vceqq_u8(m,vdupq_n_u8(' ')),vceqq_u8(m,vdupq_n_u8('\\t')));","const uint8x16_t sep=vcleq_u8(m,vdupq_n_u8(' '));")
            fast=fast.replace('text[n]==0',"(text[n]!=' ' && text[n]!='\\t')")
        s=s.replace('#include "cs_disasm_internal.h"', '#include "cs_disasm_internal.h"\n'+fast)
        s=s.replace('bool stream_length_valid)','bool stream_length_valid, bool direct)')
        s=s.replace('X86_postprinter);','X86_postprinter, false);')
        s=s.replace('code, known_length);','code, known_length, private_stream);')
        p=s.index('if (private_stream) {')
        s=s[:p]+s[p:].replace("ss.buffer[0] = '\\0';","memset(ss.buffer,0,"+("64" if 'wide' in name else "48")+");",1)
        p=s.index("memset(insn->mnemonic",s.index('static inline void fill_insn'))
        s=s[:p]+"""if (direct && text <= OS->buffer+16 && split_small(insn,text))
        goto custom;
    """+s[p:]
        s=s.replace('// we might have customized mnemonic','custom:\n\t// we might have customized mnemonic')
    return compile_one(name,"cs.c",s)

modes="control guard split simplesplit simplewide simplelong guardsimplewide guardsimplesplit".split()
for name in modes:
    link(name,[fast_split(name)])
assert (build/"world-control").read_bytes()==(build/"world-base").read_bytes()
