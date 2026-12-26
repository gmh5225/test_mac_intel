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
def scan(h,p,n):
    a=h.index('#if !X86_WIDE',h.index('/* The caller initializes *result'))
    b=h.index('#else',a)
    code='''#if !X86_WIDE
        uint32_t root = first & 255;
        uint32_t modrm = first >> 8;
        if (WORD_UNLIKELY(root == 15)) {
            root = 256 + (first >> 8 & 255);
            modrm = first >> 16;
        }
        const uint32_t plan = plans[root];
        length = ((plan >> 3) & 15) + (plan & lengths[modrm & 2047]);
'''
    if 'split' in n:
        code=code[:code.index('uint32_t root')]+'''uint32_t plan,modrm;
        if (WORD_UNLIKELY((first & 255) == 15)) {
            plan = plans[256 + (first >> 8 & 255)];
            modrm = first >> 16;
        } else {
            plan = plans[first & 255];
            modrm = first >> 8;
        }
        length = ((plan >> 3) & 15) + (plan & lengths[modrm & 2047]);
'''
    if 'select' in n or 'shift' in n:
        code=code[:code.index('uint32_t root')]+'''const bool e=(first&255)==15;
        const uint32_t root=WORD_CHOICE(e)?256+(first>>8&255):first&255;
        const uint32_t modrm=WORD_CHOICE(e)?first>>16:first>>8;
        const uint32_t plan=plans[root];
        length = ((plan >> 3) & 15) + (plan & lengths[modrm & 2047]);
'''
        if 'shift' in n:
            code=code[:code.index('const uint32_t root')]+'''const uint32_t t=WORD_CHOICE(e)?first>>8:first;
        const uint32_t modrm=t>>8;
        const uint32_t plan=plans[(e?256:0)+(t&255)];
        length = ((plan >> 3) & 15) + (plan & lengths[modrm & 2047]);
'''
    if 'same' in n:code=h[a:b]
    if 'pack' in n:
        s=p.split('/* primary */',1)[1].split('}',1)[0]
        v=list(map(int,re.findall(r'\d+',s)))
        assert len(v)==512 and max(v)>>16 < (1<<14) and max((x>>3)&31 for x in v)<8
        v=[((x>>3&7)<<29)|((x>>16)<<11)|(x>>8&255)<<3|(x&7) for x in v]
        p=p.replace(s,'\n{\n'+','.join(map(str,v))+'\n',1)
        code=code.replace('((plan >> 3) & 15)','(plan >> 29)')
        code+='\t\tid=ids[((plan>>11)&16383)+((plan>>3)&modrm&255)];\n'
        h=h.replace('#endif\n\t\tid = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];','\t\tid = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];\n#endif')
    return h[:a]+code+h[b:],p
def emit(h,n):
    if 'mask' in n:
        h,k=re.subn(r'x86_put_header\(insn, row->id, where,([^;]+?)parts.length, at\);',r'x86_write_header(insn, row->id, where,\1parts.length, at, masked);',h)
        assert k==2
        a=h.index('X86_MASKED X86_DEFINE_NEXT(Masked')
        h=h[:a]+'''#if X86_WIDE
X86_MASKED X86_DEFINE_NEXT(Exact, X86_DETAIL, Wide, true, false)
#endif
'''+h[a:]
        a=h.index('if (handle->detail_opt && __builtin_cpu_supports("avx2")')
        h=h[:a]+'''#if X86_WIDE
        if(handle->detail_opt && __builtin_cpu_supports("avx512bw") && __builtin_cpu_supports("avx512vl") && __builtin_cpu_supports("avx2") && __builtin_cpu_supports("bmi2"))return X86_FUNCTION(nextExact);
#endif
        '''+h[a:]
    if 'plain' in n:
        a=h.index('to = x86_put_wide(to,\n')
        h=h[:a]+'''if (writer==X86_PLAIN) {
            const x86_word_wide *last=wides+x86_entry((uint32_t)(slots[0]>>32),word);
            word_copy(to,(const char *)last,sizeof(*last));
            to[sizeof(*last)-1]=0;
            return;
        }
        '''+h[a:]
    if 'early' in n:
        a=h.index('X86_FUNCTION(put_detail)');b=h.index('#undef X86_PATCH',a);b=h.index('return;',b)
        h=h[:a]+h[a:b].replace('#ifdef WORD_NEON','#if defined(WORD_NEON)||defined(X86_WORD_WIDE_DETAIL)')+h[b:]
    if 'sparse' in n:h=h.replace('word_put_common(detail, record, X86_BLOCK_OUTPUT);','word_put_common(detail, record, false);')
    return h
def arm(c):
    a=c.index('/* A32 data-processing immediates')
    return c[:a]+'''if (cond!=15 && (code[3]&15)==5 && !(code[2]&0x20) && (code[2]&15)!=15 && (code[1]>>4)!=15) {
        static const uint16_t ops[] = { ARM_STRi12, ARM_LDRi12, ARM_STRBi12, ARM_LDRBi12 };
        return ops[((code[2]>>5)&2)|((code[2]>>4)&1)];
    }
    '''+c[a:]
def a64(c):
    a=c.index('const unsigned top = word >> 24;',c.index('static unsigned scanImmediateOpcode'))
    return c[:a]+'''if ((word&0x7f200000u)==0x2a000000u && (word>>31 || !(word&0x8000))) return word>>31?AArch64_ORRXrs:AArch64_ORRWrs;
    if ((word&0x7f800000u)==0x52800000u && (word>>31 || !(word&0x400000))) return word>>31?AArch64_MOVZXi:AArch64_MOVZWi;
    '''+c[a:]
def flag(h,n):
    s='detail = insn->detail;\n#ifdef CS_DECODE_FIXED_TEXT_ITERATOR'
    assert s in h
    h=h.replace(s,'insn->illegal = false;\n\t'+s)
    if 'guard' in n:h=h.replace('if (CS_DECODE_LIKELY(!handle->detail_opt))','if (CS_DECODE_UNLIKELY(detail && !handle->detail_opt))')
    if 'null' in n:
        h=h.replace('#else\n\tif (CS_DECODE_LIKELY(!handle->detail_opt))','#else\n\tif (!detail) return cs_disasm_iter_body(handle, code, size, address, insn, allow_scan);\n\tif (CS_DECODE_LIKELY(!handle->detail_opt))')
    return h
xs,ds,gs=(['shared', 'split', 'select', 'shift', 'samepack', 'splitpack', 'sharedpack', 'selectpack'], ['mask', 'plain', 'early', 'sparse', 'plainmask', 'maskplainsparse', 'plainmaskearly'], ['flag', 'guard', 'null', 'leaves', 'leavesguard', 'leavesnull'])

def snap(n,obj,symbols):
    out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
    (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in symbols)))
x86=platform.machine()=='x86_64'
if x86:
    c=(src/arch).read_text()
    h=(src/'arch/X86/X86WordDecode.h').read_text()
    p=(src/'arch/X86/X86GenWordScan.inc').read_text()
    for n in ['control']+xs+ds:
        hh,pp=scan(h,p,n) if n in xs else (emit(h,n),p)
        if pp!=p:
            (build/n).mkdir(exist_ok=True)
            (build/n/'X86GenWordScan.inc').write_text(pp)
        obj=compile_one(n,arch,c,hh)
        link(n,[obj])
        if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
        snap(n,obj,['x32_nextMasked','x32_nextVector'] if n in xs else ['x64_nextWide','x64_nextExact','x64_rareWide']+(['x32_nextMasked','x32_nextVector'] if n=='control' else []))
path='arch/X86/X86DisassemblerDecoder.c'
cc=(src/path).read_text()
it=(src/'cs_disasm_internal.h').read_text()
extra=[compile_one('extra',f,edit((src/f).read_text())) for f,edit in [('arch/ARM/ARMMapping.c',arm),('arch/AArch64/AArch64Mapping.c',a64)]]
for n in ['check']+gs:
    data=cc if n=='check' else cc.replace('#include "../../cs_disasm_internal.h"',flag(it,n))
    obj=compile_one(n,path,data)
    link(n,[obj]+(extra if 'leaves' in n else []))
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['disasmIterOtherArch','cs_disasm_iter_default'])
