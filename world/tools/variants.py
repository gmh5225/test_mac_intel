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
def change(h,n):
    if n=='control':return h
    if n.startswith('flat'):
        h=h.replace('X86_DEFINE_NEXT(Masked, X86_ID, ID, true, !X86_WIDE)','X86_DEFINE_NEXT(Masked, X86_ID, ID, true, false)')
    if n.startswith('branch'):
        h=h.replace('X86_DEFINE_NEXT(Vector, X86_ID, ID, false, X86_WIDE)','X86_DEFINE_NEXT(Vector, X86_ID, ID, false, true)')
    if n.startswith('parallel'):
        h=h.replace('#if !X86_WIDE && !defined(WORD_SSE2)','#if !X86_WIDE')
    start=h.index('/* The caller initializes *result')
    if 'pre' in n:
        a=h.index('} else if ((first & 255) == 0x66',start)
        b=h.index('} else {\n#if X86_WIDE && defined(X86_SVE_SCAN)',a)
        body=h[a+7:b]
        h=h[:start]+'''#if !X86_WIDE
WORD_OUTLINE uint32_t X86_FUNCTION(secondary32)(uint32_t first,uint32_t *result) {
    if ((first >> 8 & 255)!=15) return 0;
    const uint32_t group=(first&255)==0x66?0:0xf4-(first&255);
    const uint32_t plan=x86_scan32.secondary[group*512+(first >> 16 & 255)];
    *result=plan>>5;
    return 3+(plan&1)+((plan>>1)&x86_scan32.address_length[first >> 24 & 2047]);
}
#endif
'''.replace('uint32_t first','uint64_t first')+h[start:a]+'''} else if ((first & 255) == 0x66 || (first & 0xfe) == 0xf2) {
#if !X86_WIDE
        return X86_FUNCTION(secondary32)(bytes, result);
#else
        '''+body.split('{',1)[1]+'''
#endif
    '''+h[b:]
    start=h.index('/* The caller initializes *result')
    if 'narrow' in n:
        a=h.index('const bool escaped',start)
        h=h[:a]+'if (!X86_WIDE) bytes=first;\n        '+h[a:]
    if 'tails' in n or 'plans' in n or 'early' in n or 'pair' in n:
        a=h.index('#if !X86_WIDE && !defined(WORD_SSE2)',start)
        b=h.index('#else',a)
        code=h[a:b]
        if 'tails' in n:
            code=code[:code.index('const uint32_t a =')] + '''
        const uint32_t root = WORD_CHOICE(escaped)? 256+(first>>8&255) : first&255;
        const uint32_t plan = plans[root];
        const uint32_t modrm = WORD_CHOICE(escaped)? first>>16:first>>8;
        const uint32_t tail = WORD_CHOICE(escaped)?lengths[first>>16&2047]:lengths[first>>8&2047];
        length=((plan>>3)&15)+(plan&tail);
'''
        elif 'plans' in n:
            code=code[:code.index('const uint32_t short_addr')] + '''
        const uint32_t plan = WORD_CHOICE(escaped) ? b : a;
        const uint32_t modrm = WORD_CHOICE(escaped)? first>>16:first>>8;
        length=((plan>>3)&15)+(plan&lengths[modrm & 2047]);
'''
        elif 'early' in n:
            code=code[:code.index('const uint32_t a =')]+'''
        const uint32_t a = plans[first & 255];
        const uint32_t short_addr = lengths[first >> 8 & 2047];
        uint32_t plan=a,modrm=first>>8;
        length=((a>>3)&15)+(a&short_addr);
        if (WORD_UNLIKELY(escaped)) {
            plan=plans[256+(first>>8&255)];
            modrm=first>>16;
            length=((plan>>3)&15)+(plan&lengths[modrm&2047]);
        }
'''
        elif 'pair' in n:
            code=code[:code.index('const uint32_t modrm')]+'''
        const uint32_t plan = WORD_CHOICE(escaped) ? b : a;
        const uint32_t modrm = WORD_CHOICE(escaped)? first>>16:first>>8;
        const uint32_t tail = WORD_CHOICE(escaped)?long_addr:short_addr;
        length=((plan>>3)&15)+(plan&tail);
'''
        code=code.replace('#if !X86_WIDE && !defined(WORD_SSE2)','#if !X86_WIDE')
        h=h[:a]+code+h[b:]
    return h
def change_thumb(s,n):
    if n=='control':return s
    i=s.index('static inline unsigned thumbScanOpcode(')
    j=s.index('return opcodes[code[1] >> 3];',i)
    if 'shifts' in n:
        z=s.index('[0x04] =',i)
        return s[:z]+'[1]=ARM_tLSRri,[2]=ARM_tASRri, '+s[z:]
    if n=='cond':
        return s[:j]+'''if(code[1]>=0xd0 && code[1]<0xde)return ARM_tBcc;
    '''+s[j:]
    regs=['STRr','STRHr','STRBr','LDRSB','LDRr','LDRHr','LDRBr','LDRSH']
    adds=['ADDrr','SUBrr','ADDi3','SUBi3']
    if n=='rm':
        return s[:j]+'''if((code[1]&240)==0x50){
          static const uint16_t op[]={'''+','.join('ARM_t'+r for r in regs)+'''};
          return op[code[1]>>1&7];
        }
    '''+s[j:]
    codes=[None]*256
    for a,b in re.findall(r'\[(0x\w+)\] = ARM_t(\w+)',s[i:j]):
        k=int(a,0)*8
        codes[k:k+8]=[b]*8
    assert sum(r is not None for r in codes)==128
    if n!='high':
        codes[8:16]=['LSRri']*8
        codes[16:24]=['ASRri']*8
        codes[24:32]=[x for x in adds for _ in range(2)]
        codes[0x50:0x60]=[x for x in regs for _ in range(2)]
        if n=='all':codes[0xd0:0xde]=['Bcc']*14
    k=s.index('= {',i)+3
    return s[:k].replace('uint16_t opcodes[32]','uint16_t opcodes[256]')+','.join('ARM_t'+x if x else '0' for x in codes)+'''};return opcodes[code[1]];'''+s[j+len('return opcodes[code[1] >> 3];'):]
xlabels=['parallel', 'flat', 'branch', 'pre', 'narrow', 'flatnarrow', 'parallelpre', 'early', 'tails', 'plans', 'pair', 'pairpre', 'earlypre', 'flatpre']
tlabels=['shifts', 'cond', 'rm', 'high', 'full', 'all']

for arm in [False,True]:
    path='arch/ARM/ARMMapping.c' if arm else arch
    c=(src/path).read_text()
    h=(src/'arch/X86/X86WordDecode.h').read_text()
    labels=tlabels if arm else xlabels
    if arm:
        obj=compile_one('armcontrol',path,c)
        link('armcontrol',[obj])
        assert (build/'world-armcontrol').read_bytes()==(build/'world-word').read_bytes()
    for n in labels if arm else ['control']+labels:
        obj=compile_one(n,path,change_thumb(c,n) if arm else c,None if arm else change(h,n))
        link(n,[obj])
        if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
        out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
        (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in ('x32_nextID','x32_nextVector','x32_nextMasked','ARM_scanID'))))
