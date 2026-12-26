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
        (folder / "RISCVScan.h").write_text(header)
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
def variant(root,arch,name):
    src=(root/arch).read_text()
    if 'RISCV' in arch:
        h=(root/'arch/RISCV/RISCVScan.h').read_text()
        i=h.index('const unsigned index = ((word >> 13)')
        j=h.index('const unsigned encoding = ((word >> 13)',i)
        inject=''
        if 'addi' in name:
            inject+='''if ((word & 0xe003) == 0x2001 && (word & 0xf80) &&
                 RISCV_getFeatureBits(mode, RISCV_Feature64Bit)) return RISCV_C_ADDIW;
        '''
        if 'upper' in name:
            inject+='''if ((word & 0xe003) == 0x6001 && (word & 0x107c) && (word&0xf80))
                return (word&0xf80)==0x100? RISCV_C_ADDI16SP:RISCV_C_LUI;
        '''
        if 'andi' in name:
            inject+='''if ((word&0xec03)==0x8801) return RISCV_C_ANDI;
        '''
        if 'slli' in name:
            inject+='''if ((word&0xe003)==2 && (word&0xf80) && (word&0x107c) && RISCV_getFeatureBits(mode, RISCV_Feature64Bit))return RISCV_C_SLLI;
        '''
        if 'jump' in name:
            inject+='''if ((word&0xe003)==0x2001 && !RISCV_getFeatureBits(mode, RISCV_Feature64Bit))return RISCV_C_JAL;
        '''
        i=h.index('return 0;\n}',i)
        j=h.index('return 0;',h.index('default:',j))
        h=h[:i]+inject+h[i:j]+inject+h[j:]
        return src,h
    if 'mark' in name:src='#define CAPSTONE_AARCH64_FORMAT_MARKUP\n'+src
    if 'alias' in name:
        src=src.replace('MCInst_setIsAlias(MI, isAlias);','do { MI->isAliasInstr=isAlias; MI->flat_insn->is_alias=isAlias; } while(0);')
    if 'closed' in name:
        i=src.index('#if defined(CAPSTONE_PPC_DEDICATED_MAPPING)')
        j=src.index('/* A closed',i)
        src=src[:i]+'#if 1\n'+src[j:]
    if 'short' in name:
        a='SStream_concat0(O, RegName);'
        assert a in src
        src=src.replace(a,'''if(RegName && RegName[0] && RegName[1]){
              if (!RegName[2])SStream_concat0_small(O,RegName,2);
              else if (!RegName[3])SStream_concat0_small(O,RegName,3);
              else SStream_concat0(O,RegName);
            }else SStream_concat0(O,RegName);''')
    return src,None

sets={'arch/RISCV/RISCVDisassembler.c': 'addi upper andi slli upperaddi upperaddiandi upperaddijumpandislli', 'arch/PowerPC/PPCInstPrinter.c': 'closed short closedshort alias closedalias shortalias closedshortalias', 'arch/ARM/ARMInstPrinter.c': 'mark armalias markalias'}
control=[]
for arch,tests in sets.items():
    obj=compile_one("control",arch,*variant(src,arch,"control"))
    control.append(obj)
    for name in tests.split():
        obj=compile_one(name,arch,*variant(src,arch,name))
        link(name,[obj])
link("control",control)
assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
