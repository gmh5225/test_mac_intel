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
def xvariant(c,h,p,n):
    if n=='control':return c,h,p
    # Avoid selecting the masked path even on AVX512. Do not change CPU checks on the AVX2 path.
    h=h.replace('if (__builtin_cpu_supports("avx512bw")', 'if (!X86_WIDE && __builtin_cpu_supports("avx512bw")')
    if 'scalar' in n:
        h=h.replace('if (__builtin_cpu_supports("avx2")','if (!X86_WIDE && __builtin_cpu_supports("avx2")')
    if 'flat' in n:
        h=h.replace('X86_DEFINE_NEXT(Vector, X86_ID, ID, false, X86_WIDE)','X86_DEFINE_NEXT(Vector, X86_ID, ID, false, false)')
    if 'noadd' in n or 'compact' in n:
        i=p.index('} x86_scan64 = {')
        a=p.index('#ifdef X86_MASKED',i)
        b=p.index('#else',a)
        e=p.index('#endif',b)
        p=p[:a]+p[b+5:e]+p[e+6:]
        h=h.replace('#ifndef X86_MASKED\n\t\tlength += rex;\n#endif','length += rex;')
    if 'compact' in n:
        i=p.index('} x86_scan64 = {')
        a=p.index('/* primary */',i)
        b=p.index('/* ids */',a)
        v=list(map(int,re.findall(r'\d+',p[a:b])))
        assert len(v)==8704 and v[:512]==v[512:1024]
        p=p[:a]+'{'+', '.join(map(str,v[512:]))+'},\n'+p[b:]
        p=p.replace('primary[8704]','primary[8192]')
        h=h.replace('((first & 15) + 1) * 512','(first & 15) * 512')
    if 'fields' in n or 'tail' in n:
        i=p.index('} x86_scan64 = {')
        a=p.index('/* primary */',i)
        b=p.index('#else',a)
        v=list(map(int,re.findall(r'\d+',p[a:b])))
        assert len(v)==8704 and all(((t>>8)&255) in (0,255)for t in v)
        if 'fields'in n:
            v=[(t&0xffff0000)|((t>>8)&255)|((t&127)<<8) for t in v]
            ll='((plan>>11)&15)+((plan>>8)&tail)'
        else:
            v=[(t&0xffff0000)|((t>>8)&255)|((t>>3)&15)<<8|(t&7)<<12 for t in v]
            ll='((plan>>8)&15)+((plan>>12)&tail)'
        p=p[:a]+'{'+', '.join(map(str,v))+'},\n'+p[b:]
        old='length = ((plan >> 3) & 15) + (plan & tail);'
        row='id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];'
        assert old in h and row in h
        h=h.replace(old,'if(X86_WIDE) length='+ll+';else '+old)
        h=h.replace(row, 'if(X86_WIDE)id=ids[(plan>>16) + (plan & modrm & 255)];else '+row)
    if 'dual' in n:
        i=h.index('if (split_map) {',h.index('/* On SSE2 hosts selecting'))
        j=h.index('const uint32_t tail = lengths',i)
        h=h[:i]+'''if (split_map) {
              const uint32_t a = plans[base + (bytes & 255)];
              const uint32_t b = plans[base + 256 + (bytes>>8 &255)];
              plan=WORD_CHOICE(escaped) ? b : a;
              modrm=WORD_CHOICE(escaped) ? bytes>>16 : bytes>>8;
            }else {'''+h[h.index('const uint32_t root =',i):]
    if 'shift' in n:
        old='bytes = WORD_CHOICE(rex) ? bytes >> 8 : bytes;'
        h=h.replace(old,'bytes >>= (rex?8:0);')
    if 'blend' in n:
        c=c.replace('_mm_or_si128(_mm_and_si128(mask, bytes),\n\t\t\t\t      _mm_andnot_si128(mask, old))','_mm_xor_si128(old, _mm_and_si128(mask, _mm_xor_si128(old, bytes)))')
        assert '_mm_xor_si128(old' in c
    if 'branchless' in n:

        a=h.index('const uint32_t root = WORD_CHOICE(escaped) ?',h.index('/* On SSE2 hosts selecting'))
        b=h.index('const uint32_t tail = lengths',a)
        h=h[:a]+'''const uint32_t top=(uint32_t)(bytes >> (escaped ? 8:0));
             plan=plans[base+(escaped<<8)+(top&255)];
             modrm=top>>8;
            }
            '''+h[b:]
        h=h.replace('X86_DEFINE_NEXT(Vector, X86_ID, ID, false, X86_WIDE)','X86_DEFINE_NEXT(Vector, X86_ID, ID, false, false)')
    return c,h,p
def power(s):
    return s.replace('return primary[major];','''if ((major & 59)==58 && !(bytes[0]&3))
        return major==58?PPC_LD:PPC_STD;
    if (major==58 && (bytes[0]&3)==2)return PPC_LWA;
    return primary[major];''')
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

labels=['avx', 'scalarnoadd', 'scalar', 'flat', 'flatnoadd', 'shift', 'noadd', 'compact', 'dual', 'fields', 'tail', 'branchless', 'branchlessfields']
rvlabels=['flag', 'trie', 'flagtrie', 'operflagtrie']
folder=src/'arch/X86'
p=(folder/'X86GenWordScan.inc').read_text()
c=(src/arch).read_text()
h=(folder/'X86WordDecode.h').read_text()
r='arch/RISCV/RISCVInstPrinter.c'
pp='arch/PowerPC/PPCMapping.c'
for name in ['control','ds']+rvlabels+(labels if platform.machine()=='x86_64' else []):
    objs=[]
    if name=='control' or name in labels:
        trialpath=build/name
        trialpath.mkdir(exist_ok=True)
        data,header,ppp=xvariant(c,h,p,name)
        (trialpath/'X86GenWordScan.inc').write_text(ppp)
        objs.append(compile_one(name,arch,data,header))
    if name=='control' or name in rvlabels:
        objs.append(compile_one(name,r,rv((src/r).read_text(),name)))
    if name in ['control','ds']:
        s=(src/pp).read_text()
        objs.append(compile_one(name,pp,power(s) if name=='ds' else s))
    link(name,objs)
    if name=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    if name in labels:
        out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',objs[0]],text=True)
        (asm/(name+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if 'x64_nextVector>:' in k or 'x64_nextID>:' in k))
