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
    if name in ("fields","tied","minimal","control","x86"):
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
orig=(src/"cs.c").read_text()
for name in ("control","fields","tied","minimal"):
    # Only for built-in constructed ARM, A64, PPC and RV callbacks that
    # cannot read the EVM, TMS, WASM or HPPA private payloads. Keep ties.
    s=orig
    key="MCInst_InitStorage(&mci, handle->arch, false);"
    point=s.index(key,s.index("if (constructed)"))
    if name=="fields":
        body='''{
            MCInst_InitX86(&mci);
            memset(mci.tied_op_idx, -1, sizeof(mci.tied_op_idx));
        }'''
    elif name=="tied":
        body='''{
            memset(&mci, 0, offsetof(MCInst, Operands) + sizeof(mci.Operands[0]));
            memset((char *)&mci + offsetof(MCInst,flat_insn), 0,offsetof(MCInst,tied_op_idx) - offsetof(MCInst,flat_insn));
            memset(mci.tied_op_idx, -1, sizeof(mci.tied_op_idx));
            memset((char *)&mci + offsetof(MCInst,ac_idx),0,sizeof(mci)-offsetof(MCInst,ac_idx));
        }'''
    elif name=="minimal":
        # The three fields before x86opsize are assigned explicitly
        # after initialization. Retain the default flags and all ties.
        body='''{
            memset(&mci, 0, offsetof(MCInst, Operands) + sizeof(mci.Operands[0]));
            memset((char *)&mci + offsetof(MCInst,x86opsize), 0,offsetof(MCInst,tied_op_idx) - offsetof(MCInst,x86opsize));
            memset(mci.tied_op_idx, -1, sizeof(mci.tied_op_idx));
            memset((char *)&mci + offsetof(MCInst,ac_idx),0,offsetof(MCInst,evm_data)-offsetof(MCInst,ac_idx));
            memset((char *)&mci + offsetof(MCInst,MRI),0,offsetof(MCInst,hppa_ext)-offsetof(MCInst,MRI));
            memset((char *)&mci + offsetof(MCInst,MAI),0,sizeof(mci)-offsetof(MCInst,MAI));
        }'''
    else:body=key
    s=s[:point]+body+s[point+len(key):]
    link(name,[compile_one(name,"cs.c",s)])
assert (build/"world-control").read_bytes()==(build/"world-base").read_bytes()
