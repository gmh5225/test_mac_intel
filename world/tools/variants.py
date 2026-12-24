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
def native_slots(name, arch, metadata):
    key = arch.lower()
    path = "arch/" + ("PowerPC" if arch == "PPC" else arch) + "/" + arch + "Mapping.c"
    body = (src/path).read_text()
    if arch != "AArch64":
        folder = build/name
        folder.mkdir(exist_ok=True)
        hh = (src/"Mapping.h").read_text()
        if arch == "RISCV":
            mc = (src/"Mapping.c").read_text()
            at = mc[mc.index("#define DEFINE_get_detail_op_at("):mc.index("DEFINE_get_detail_op_at(arm,")]
            hh = hh.replace("DECL_get_detail_op_at(riscv, RISCV);", at + "static inline DEFINE_get_detail_op_at(riscv, RISCV, RISCV);")
        else:
            hh = hh.replace(f"DECL_get_detail_op({key}, {arch});",
                            f"static inline DEFINE_get_detail_op({key}, {arch}, {arch});")
        private = folder / (arch + "Slot.h")
        private.write_text(hh)
        body = body.replace('#include "../../Mapping.h"', '#include "' + private.name + '"')
    if metadata and arch in ("ARM","AArch64","PPC"):
        start = body.index("void "+arch+"_set_instr_map_data") if arch != "PPC" else body.index("static void PPC_map_detail(")
        left, right = body[:start], body[start:]
        if arch == "ARM":
            right = right.replace("MI->flat_insn->id = arm_insns[MCInst_getOpcode(MI)].mapid;",
                    "const insn_map *row = &arm_insns[MCInst_getOpcode(MI)];\n\tMI->flat_insn->id = row->mapid;",1)
        if arch == "AArch64":
            right = right.replace("map_cs_id(MI, aarch64_insns, ARR_SIZE(aarch64_insns));", """const unsigned idx = MCInst_getOpcode(MI);
    if (idx < ARR_SIZE(aarch64_insns) && aarch64_insns[idx].id == idx &&
        (idx == 0 || aarch64_insns[idx-1].id < idx) &&
        (idx + 1 == ARR_SIZE(aarch64_insns) || aarch64_insns[idx+1].id > idx))
        MI->flat_insn->id = aarch64_insns[idx].mapid;
    else
        map_cs_id(MI, aarch64_insns, ARR_SIZE(aarch64_insns));""",1)
        for target, field in (("implicit_reads","regs_use"),("implicit_writes","regs_mod"),("groups","groups")):
            op = "map_" + target + "(MI, " + key + "_insns);"
            assert op in right
            right = right.replace(op, "if (row->" + field + "[0])\n\t\t" + op,1)
        body = left + right
    return compile_one(name,path,body)


def stream(name):
    s=(src/"cs.c").read_text()
    # Preserve the first visible NUL even for shortened aliases and embedded NUL.
    if name in ("visible","joined","wordcopy"):
        key = "if (stream_length_valid) {\n#ifdef CS_MIPS_VISIBLE_OPERANDS"
        assert key in s
        s=s.replace(key, """if (stream_length_valid) {
#ifdef CS_MIPS_VISIBLE_OPERANDS""")
        s=s.replace("code, known_length);","code, known_length || private_stream);")
        s=s.replace("#ifdef CS_MIPS_VISIBLE_OPERANDS","#if defined(CS_MIPS_VISIBLE_OPERANDS) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)")
        s=s.replace("!postprinter && !stream_length_valid","!postprinter")
        if name=="wordcopy":
            a=s.index("if (length > 32) {")
            b=s.index("\n\t} else {\n\t\tfor (off = 0; operands[off]",a)
            s=s[:a]+"memcpy(insn->op_str, operands, length);"+s[b:]
    if name in ("words","fused"):
        a=s.index("\t\tfor (off = 0; operands[off]")
        b=s.index("\n\t}",a)
        # Every full block before the cursor is initialized. Stop at an
        # earlier NUL even if an alias moved the visible terminator.
        s=s[:a]+"""       off=0;
        if (handle->arch != CS_ARCH_X86 && OS->index < sizeof(OS->buffer)) {
            size_t extent = MIN(OS->index, sizeof(OS->buffer));
            size_t start = (size_t)(operands - OS->buffer);
            while (start + off + 8 <= extent && off + 8 < sizeof(insn->op_str)) {
                uint64_t word;
                memcpy(&word, operands + off, 8);
                if ((word - UINT64_C(0x0101010101010101)) & ~word & UINT64_C(0x8080808080808080))
                    break;
                memcpy(insn->op_str + off, &word, 8);
                off += 8;
            }
        }
        for (; operands[off] && off < sizeof(insn->op_str)-1; ++off)
            insn->op_str[off]=operands[off];""" + s[b:]
    return compile_one(name,"cs.c",s)


link("control",[stream("control")])
assert (build/"world-control").read_bytes()==(build/"world-base").read_bytes()
slots=[native_slots("slots",a,False) for a in ("ARM","PPC","RISCV")]
full=[native_slots("mapped",a,True) for a in ("ARM","AArch64","PPC")]+slots[-1:]
link("slots",slots)
link("mapped",full)
for name in ("visible","words","wordcopy"):
    link(name,[stream(name)])
link("joined",full+[stream("joined")])
link("fused",full+[stream("fused")])
link("priorjoined",full+[stream("joined"),obj("X86WordDecoder")])
