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
def x86(c,h,name):
    # Only in this study: force nextID as used without AVX512 even on hosts with AVX512.
    if name in ('sse','bmi','branch','parallel'):
        h=h.replace('if (__builtin_cpu_supports("avx512bw")','if ((!X86_WIDE) && __builtin_cpu_supports("avx512bw")')
    if name in ('bmi','branch','parallel'):
        h=h.replace('true, true)\n#else\n__attribute__((target("avx2,bmi2")))', 'true, true)\n#endif\n__attribute__((target("avx2,bmi2")))',1).replace('X86_DEFINE_NEXT(Vector, X86_ID, ID, false, false)\n#endif','X86_DEFINE_NEXT(Vector, X86_ID, ID, false, '+('X86_WIDE' if name!='bmi' else 'false')+')')
        h=h.replace('#if !X86_WIDE\n\t\tif (__builtin_cpu_supports("avx2")','#if 1\n\t\tif (__builtin_cpu_supports("avx2")')
        if name=='parallel':
            h=h.replace('#if X86_WIDE && defined(X86_SVE_SCAN)\n/* Overlap','#if X86_WIDE && (defined(X86_MASKED) || defined(X86_SVE_SCAN))\n/* Overlap').replace('#if X86_WIDE && defined(X86_SVE_SCAN)\n\t\tif (split_map)','#if X86_WIDE && (defined(X86_MASKED) || defined(X86_SVE_SCAN))\n\t\tif (split_map)')
        assert 'if ((!X86_WIDE)' in h and '#if 1' in h and 'true, true)\n#endif\n__attribute__((target("avx2,bmi2")))' in h
    if name in ('short','both','direct'):
        # Rows with TEXT_ONLY never have X86_ROW_SHORT. VEX pair handled earlier.
        h=h.replace('if (output == X86_DETAIL && \\','if ((X86_WIDE || output == X86_DETAIL) && \\')
        assert 'X86_WIDE || output' in h
    if name in ('evex','both','direct'):
        h=h.replace('if (output == X86_DETAIL && size >= 6 &&','if ((output == X86_DETAIL || (output == X86_TEXT && !insn->detail)) && size >= 6 &&')
    if name in ('wide','direct'):
        mark='X86_DEFINE_DECODERS(Wide, X86_DETAIL)'
        h=h.replace(mark,mark+'\n#if X86_WIDE\nX86_DEFINE_NEXT(TextVector, X86_TEXT, Text, false, false)\n#endif')
        h=h.replace('if (handle->detail_opt && __builtin_cpu_supports("avx2") &&','''#if X86_WIDE
    if (!handle->detail_opt && __builtin_cpu_supports("avx2") && __builtin_cpu_supports("bmi2"))
        return X86_FUNCTION(nextTextVector);
#endif
    if (handle->detail_opt && __builtin_cpu_supports("avx2") &&''')
    return c,h
def rv(s,name):
    if 'gpr' in name:
        i=s.index('if ((unsigned)Reg - RISCV_X0')
        j=s.index('SStream_concat0(O, name);',i)
        s=s[:i]+'''if ((unsigned)Reg-RISCV_X0 <= (unsigned)(RISCV_X31-RISCV_X0)) {
        if (name[2]==0) SStream_concat0_small(O,name,2);
        else if(name[3]==0) SStream_concat0_small(O,name,3);
        else if(name[4]==0) SStream_concat0_small(O,name,4);
        else SStream_concat0(O,name);
        return;
    }
    '''+s[j:]
    if 'flag' in name:
        s=s.replace('void RISCV_LLVM_printInstruction(','''static inline void assignAlias(MCInst *MI,bool Flag) {
    MI->isAliasInstr=Flag;
    MI->flat_insn->is_alias=Flag;
}
void RISCV_LLVM_printInstruction(''').replace('MCInst_setIsAlias(MI,','assignAlias(MI,')
    if 'trie' in name:
        s=s.replace('RISCV_set_alias_id(MI, O);','if (MCInst_isAlias(MI)) RISCV_set_alias_id(MI, O); else MI->flat_insn->alias_id=0;')
    if 'oper' in name:
        s=s.replace('static inline void printOperand(', 'static inline __attribute__((always_inline)) void printOperand(')
    return s
def a64(s):
    i=s.index('const unsigned top = word >> 24;',s.index('static unsigned scanImmediateOpcode'))
    return s[:i]+'''if((word & 0x3f800000u)==0x39000000u) {
        static const unsigned opcodes[4][2]={
          {AArch64_STRBBui,AArch64_LDRBBui}, {AArch64_STRHHui,AArch64_LDRHHui},
          {AArch64_STRWui,AArch64_LDRWui}, {AArch64_STRXui,AArch64_LDRXui}};
        return opcodes[word>>30][word>>22 & 1];
    }
    '''+s[i:]

import platform
x86_host=platform.machine()=='x86_64'
printer='arch/RISCV/RISCVInstPrinter.c'
mapping='arch/AArch64/AArch64Mapping.c'
c0=(src/arch).read_text()
h0=(src/'arch/X86/X86WordDecode.h').read_text()
for name in ('control evex short both a64 gpr flag trie flagtrie gprflag gprflagtrie oper operflagtrie'.split()+('sse bmi branch parallel wide direct'.split() if x86_host else [])):
    objs=[]
    if name in ('control','sse','bmi','branch','parallel','short','evex','both','wide','direct'):
        c,h=x86(c0,h0,name)
        objs.append(compile_one(name,arch,c,h))
    if name in ('control','a64'):
        s=(src/mapping).read_text()
        objs.append(compile_one(name,mapping,a64(s) if name=='a64' else s))
    if 'flag' in name or name in ('control','gpr','trie','oper'):
        objs.append(compile_one(name,printer,rv((src/printer).read_text(),name)))
    link(name,objs)
    if name=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    with (asm/(name+'.asm')).open('wb')as f:
        sp.run(['llvm-objdump-18','-dr','--no-show-raw-insn',*objs],stdout=f,check=True)
