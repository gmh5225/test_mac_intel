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

import re,platform
def front(c,h,p,n):
    if n=='control':return c,h,p
    h=h.replace('if (__builtin_cpu_supports("avx512bw")', 'if (!X86_WIDE && __builtin_cpu_supports("avx512bw")')
    i=h.index('/* The caller initializes *result')
    a=h.index('if (X86_WIDE && (first & 0xfe) == 0xc4)',i)
    b=h.index('} else if ((first & 255) == 0x66',a)
    e=h.index('} else {\n#if X86_WIDE && defined(X86_SVE_SCAN)',b)
    vx=h[a:b]
    secondary=h[b+7:e]
    f='''const uint32_t first = (uint32_t)bytes;
    const uint8_t *lengths = x86_scan32.address_length;
    uint32_t id, length;
    (void)code;(void)lengths;
    '''
    def outlined(tail,body):
        return 'WORD_OUTLINE uint32_t X86_FUNCTION('+tail+')(const uint8_t *code, uint64_t bytes,uint32_t *result){\n'+f+body+'}\n*result=id;return length;\n}\n'
    extra=''
    if 'vex' in n:
        extra+=outlined('take_vex',vx+'} else {return 0;')
        vx='if (X86_WIDE && (first & 0xfe) == 0xc4){return X86_FUNCTION(take_vex)(code,bytes,result);'
    if 'pre' in n:
        extra+=outlined('take_pre',secondary+'} else {return 0;')
        secondary='if ((first & 255) == 0x66 || (first & 0xfe) == 0xf2) { return X86_FUNCTION(take_pre)(code,bytes,result);'
    if 'special'in n:
        extra+=outlined('take_prefix',vx+'} else '+secondary+'} else {return 0;')
        vx='if ((X86_WIDE && (first&0xfe)==0xc4) || (first&255)==0x66 || (first&0xfe)==0xf2){return X86_FUNCTION(take_prefix)(code,bytes,result);'
        secondary='if(0){return 0;'
    h=h[:i]+extra+h[i:a]+vx+'} else '+secondary+h[e:]
    if 'flat' in n:h=h.replace('X86_DEFINE_NEXT(Vector, X86_ID, ID, false, X86_WIDE)','X86_DEFINE_NEXT(Vector, X86_ID, ID, false, false)')
    if 'fast'in n:
        # Fuse the escape test with the lead or REX byte rather than waiting for the shift.
        i=h.index('const bool escaped = (bytes & 255) == 0x0f;',h.index('/* The caller initializes *result'))
        h=h[:i]+'''const bool escaped = (first&255)==15 || ((first&0xfff0)==0xf40);
        '''+h[h.index('#if !X86_WIDE',i):]
    if 'narrow' in n:
        i=h.index('const bool rex = X86_WIDE && (first & 0xf0)',h.index('/* The caller initializes *result'))
        h=h[:i]+h[i:].replace('bytes = WORD_CHOICE(rex) ? bytes >> 8 : bytes;', 'bytes = WORD_CHOICE(rex) ? (bytes >> 8)&0xffffffffu : first;',1)
    if 'rol'in n:
        i=h.index('const unsigned base =',h.index('/* On SSE2 hosts selecting'))
        j=h.index('/* An explicit escape',i)
        h=h[:i]+'''const unsigned base = WORD_CHOICE(rex) ? ((first & 15)*512) : 8192;
        '''+h[j:]
        a=p.index('/* primary */',p.index('} x86_scan64 = {'))
        b=p.index('#else',a)
        v=list(map(int,re.findall(r'\d+',p[a:b])))
        assert len(v)==8704
        p=p[:a]+'/* primary */{'+', '.join(map(str,v[512:]+v[:512]))+'},\n'+p[b:]
    if 'sse' in n:
        h=h.replace('target("avx2,bmi2")','target("bmi2")')
    if 'length' in n:
        # Unconditional ID indexing also allows the address tail to be summed as a byte.
        a=p.index('/* primary */',p.index('} x86_scan64 = {'))
        b=p.index('#else',a)
        v=list(map(int,re.findall(r'\d+',p[a:b])))
        assert len(v)==8704
        v=[(t&0xffff0000)|((t>>8)&255)|((t>>3)&15)<<8|(t&7)<<12 for t in v]
        p=p[:a]+'/* primary */{'+', '.join(map(str,v))+'},\n'+p[b:]
        a='length = ((plan >> 3) & 15) + (plan & tail);'
        b='id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];'
        h=h.replace(a,'if(X86_WIDE) length=((plan>>8)&15)+((plan>>12)&tail);else '+a)
        h=h.replace(b, 'if(X86_WIDE)id=ids[(plan>>16) + (plan & modrm & 255)];else '+b)
    if 'index' in n:
        i=h.index('const unsigned base =',h.index('/* On SSE2 hosts selecting'))
        j=h.index('const uint32_t tail = lengths[modrm',i)
        h=h[:i]+'''const unsigned bank= ((first&15)+1)*512;
        const unsigned base= WORD_CHOICE(rex)?bank:0;
        const uint32_t modrm = WORD_CHOICE(escaped)?bytes>>16:bytes>>8;
        const uint32_t root= WORD_CHOICE(escaped)?(256+(bytes>>8&255)):(bytes&255);
        const uint32_t plan=plans[base+root];
        '''+h[j:]
    return c,h,p
def bank(c,h,p,n):
    normal=n.removeprefix('auto')
    shifted='rx' in normal or 'small' in normal
    c,h,p=front(c,h,p,normal.replace('rx','rol').replace('small','rol'))
    if 'auto' in n:
        h=h.replace('if (!X86_WIDE && __builtin_cpu_supports("avx512bw")', 'if (__builtin_cpu_supports("avx512bw")')
    if shifted:
        a=p.index('/* primary */',p.index('} x86_scan64 = {'))
        b=p.index('#else',a)
        v=list(map(int,re.findall(r'\d+',p[a:b])))
        assert len(v)==8704 and v[:512]!=v[8192:]
        banks=[v[i:i+512]for i in range(0,len(v),512)]
        assert all(banks[k]==banks[k&13]for k in range(16))
        if 'rx' in normal:
            z=banks[:14]
            z[2]=banks[16]
            key='WORD_CHOICE(rex) ? ((first & 13)*512) : 1024;'
        else:
            z=[banks[k] for k in (0,1,4,5,8,9,12,13,16)]
            key='WORD_CHOICE(rex) ? (((first&1)<<9)|((first&12)<<8)) : 4096;'
        flat=[x for r in z for x in r]
        p=p[:a]+'/* primary */{'+', '.join(map(str,flat))+'},\n'+p[b:]
        p=p.replace('primary[8704]',f'primary[{len(flat)}]',1)
        assert 'WORD_CHOICE(rex) ? ((first & 15)*512) : 8192;' in h
        h=h.replace('WORD_CHOICE(rex) ? ((first & 15)*512) : 8192;',key)
    return c,h,p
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
def rv2(s,n):
    if 'range' in n:
        s=s.replace('#define GEN_UNCOMPRESS_INSTR','#define CAPSTONE_RISCV_ONLY\n#define GEN_UNCOMPRESS_INSTR').replace('#undef MCInst_addOperand2','#undef CAPSTONE_RISCV_ONLY\n#undef MCInst_addOperand2')
    if 'inline' in n:
        s=s.replace('#define GEN_UNCOMPRESS_INSTR','#define GEN_UNCOMPRESS_INSTR').replace('#include "RISCVGenCompressedInstructionsInfo.inc"', '#pragma clang attribute push(__attribute__((always_inline)), apply_to=function)\n#include "RISCVGenCompressedInstructionsInfo.inc"\n#pragma clang attribute pop')
    if 'outline' in n:
        s=s.replace('#include "RISCVGenCompressedInstructionsInfo.inc"', '#pragma clang attribute push(__attribute__((noinline)), apply_to=function)\n#include "RISCVGenCompressedInstructionsInfo.inc"\n#pragma clang attribute pop')
    if 'plain' in n:
        s=s.replace('#include <capstone/capstone.h>', '#undef RISCV_INLINE_REGISTER_CLASSES\n#include <capstone/capstone.h>')
    if 'reg' in n:
        s=s.replace('const char *doGetRegisterName(MCRegister Reg)', 'static inline const char *getPrintedName(MCRegister Reg)').replace('static inline void printRegName(SStream *O, MCRegister Reg)','const char *doGetRegisterName(MCRegister Reg){return getPrintedName(Reg);}\nstatic inline void printRegName(SStream *O, MCRegister Reg)').replace('const char *name = doGetRegisterName(Reg);','const char *name = getPrintedName(Reg);')
    return rv(s,n)

labels=['avx', 'rol', 'rx', 'small', 'fastrol', 'fastrx', 'fastsmall', 'vexrol', 'vexrx', 'vexsmall', 'vexprerol', 'vexprerx', 'flatrol', 'autorol', 'autorx', 'autosmall']
rvlabels=['flagtrie', 'range', 'rangeflagtrie', 'flag', 'trie', 'inline', 'rangeinline', 'outline', 'plain', 'plainflagtrie', 'reg', 'regflagtrie']
folder=src/'arch/X86'
p=(folder/'X86GenWordScan.inc').read_text()
c=(src/arch).read_text()
h=(folder/'X86WordDecode.h').read_text()
if platform.machine()=='x86_64':
    for name in ['control']+labels:
        trialpath=build/name
        trialpath.mkdir(exist_ok=True)
        data,header,ppp=bank(c,h,p,name)
        (trialpath/'X86GenWordScan.inc').write_text(ppp)
        obj=compile_one(name,arch,data,header)
        link(name,[obj])
        if name=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
        out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
        (asm/(name+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if 'x64_nextVector>:' in k))
else:
    printer='arch/RISCV/RISCVInstPrinter.c'
    for name in ['control']+rvlabels:
        obj=compile_one(name,printer,rv2((src/printer).read_text(),name))
        link(name,[obj])
        if name=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
