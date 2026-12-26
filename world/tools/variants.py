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


link("word")
arch = "arch/X86/X86WordDecoder.c"

import re,platform
def snap(n,obj,symbols):
    out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
    (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in symbols)))
def armcost(a,n):
    i=a.index('cs_detail *out = MI->flat_insn->detail;',a.index('void ARM_set_instr_map_data'))
    j=a.index('if (row->regs_use[0])',i)
    if 'group' in n:
        a=a[:j]+'''if (!(row->regs_use[0] | row->regs_mod[0] | out->regs_write_count |
              out->groups_count | row->groups[1]) && row->groups[0]) {
        out->groups[0]=row->groups[0];
        out->groups_count=1;
        return;
    }
    '''+a[j:]
    if 'fresh' in n:
        a=a[:j]+'''if (!(row->regs_use[1] | row->regs_mod[1] | out->regs_write_count |
             out->regs_read_count | out->groups_count | row->groups[1]) && row->groups[0]) {
        if(row->regs_use[0]) {
           out->regs_read[0]=row->regs_use[0];
           out->regs_read_count=1;
        }
        if(row->regs_mod[0]) {
           out->regs_write[0]=row->regs_mod[0];
           out->regs_write_count=1;
           ARM_check_updates_flags(MI);
        }
        out->groups[0]=row->groups[0];
        out->groups_count=1;
        return;
    }
    '''+a[j:]
    if 'skip' in n:
        k=a.index('ARM_check_updates_flags(MI);\n\tif (row->groups[0])',i)
        a=a[:k]+'if (out->regs_write_count) '+a[k:]
    if 'trio' in n:
        k=a.index('} else\n\t\t\tmap_groups(MI, arm_insns);',i)
        a=a[:k]+'''} else if(!out->groups_count && row->groups[1] && row->groups[2] && !row->groups[3]) {
            memcpy(out->groups,row->groups,3);
            out->groups_count=3;
        '''+a[k:]
    if 'small' in n:
        k=a.index('if (row->groups[0])',a.index('ARM_check_updates_flags(MI);',i))
        z=a.index('#else',k)
        a=a[:k]+'''if (row->groups[0]) {
       if (out->groups_count || row->groups[4])
           map_groups(MI,arm_insns);
       else {
           out->groups[0]=row->groups[0];
           if(!row->groups[1])out->groups_count=1;
           else {
                out->groups[1]=row->groups[1];
                if(!row->groups[2])out->groups_count=2;
                else {
                    out->groups[2]=row->groups[2];
                    if(row->groups[3])out->groups[3]=row->groups[3];
                    out->groups_count=3+(row->groups[3]!=0);
                }
           }
       }
    }
'''+a[z:]
    return a

def xcost(h,n):
    if 'shift' in n:
        h=h.replace('#if X86_WIDE && defined(WORD_NEON)\n\tconst uint32_t fields =','#if defined(WORD_NEON)\n\tconst uint32_t fields =')
    if 'empty' in n:
        i=h.index('word_copy(x86 + X86_IMAGE_START, image,')
        j=h.index('if (special) {',i)
        h=h[:i]+'''if (!X86_WIDE && writer==X86_NO_SLOTS) {
       word_copy(x86 + X86_IMAGE_START, image,offsetof(cs_x86, operands) - X86_IMAGE_START +
                  2 * sizeof(cs_x86_op));
       memset(detail->x86.operands+2,0,sizeof(cs_x86_op));
    }else
    '''+h[i:]
    if 'lane' in n:
        h=h.replace('#ifdef X86_WORD_WIDE_DETAIL\n\t/* Use each 32-bit field', '#if defined(X86_WORD_WIDE_DETAIL) || !X86_WIDE\n\t/* Use each 32-bit field')
    if 'late' in n:
        i=h.index('enum { spare_head')
        j=h.index('/* Unused patches',i)
        h=h[:i]+h[i:j].replace('if (!special)', 'if (!special && X86_WIDE)')+h[j:]
    if 'noescape' in n or 'twoaddr' in n or 'pairplan' in n:
        i=h.index('uint32_t root = first & 255;',h.index('/* Select the opcode and address window'))
        j=h.index('#elif !X86_WIDE',i)
        seq='''const bool e=(first&255)==15;
        const uint32_t root=WORD_CHOICE(e)?256+(first>>8&255):first&255;
        const uint32_t plan=plans[root];
        const uint32_t modrm=(uint32_t)(bytes>>(e?16:8));
        length=((plan>>3)&15)+(plan&lengths[modrm&2047]);
'''
        if 'twoaddr' in n:
            seq=seq.replace('length=((plan>>3)&15)+(plan&lengths[modrm&2047]);','''const uint32_t a=lengths[first>>8&2047],b=lengths[first>>16&2047];
        length=((plan>>3)&15)+(plan&(WORD_CHOICE(e)?b:a));''')
        if 'pairplan' in n:
            seq=seq.replace('const uint32_t root=WORD_CHOICE(e)?256+(first>>8&255):first&255;\n        const uint32_t plan=plans[root];','''const uint32_t a=plans[first&255],b=plans[256+(first>>8&255)];
        const uint32_t plan=WORD_CHOICE(e)?b:a;''')
        h=h[:i]+seq+h[j:]
    if 'pred' in n:
        h=h.replace('#if X86_WIDE && defined(X86_SVE_SCAN)\nX86_SVE_SCAN X86_DEFINE_NEXT(Predicated', '#if defined(X86_SVE_SCAN)\nX86_SVE_SCAN X86_DEFINE_NEXT(Predicated').replace('#if X86_WIDE && defined(X86_SVE_SCAN)\n\t\tconst unsigned long caps', '#if defined(X86_SVE_SCAN)\n\t\tconst unsigned long caps').replace('#ifdef HWCAP_CPUID\nX86_SVE_SCAN X86_DEFINE_NEXT(Parallel','#if X86_WIDE && defined(HWCAP_CPUID)\nX86_SVE_SCAN X86_DEFINE_NEXT(Parallel').replace('#ifdef HWCAP_CPUID\n\t\t\t/* This is only a scheduling hint', '#if X86_WIDE && defined(HWCAP_CPUID)\n\t\t\t/* This is only a scheduling hint')
    if 'tail' in n:
        i=h.index('const uint32_t invalid = plan & (~fields >> 3) & 15;')
        j=h.index('\n}',i)
        h=h[:i]+'''const uint32_t invalid=plan&(~fields>>3)&15;
    *id=WORD_CHOICE(invalid)?0:plan>>4;
    const uint32_t bits=x86_scan64.vex_shape[opcode];
    const uint32_t map=header>>13;
    const uint32_t shape=WORD_CHOICE(three && map)?(14+map-1):bits;
    return 3+three+(shape&1)+((shape>>1)&tail);'''+h[j:]
    return h

ag,arm,x86=(['check', 'skip', 'group', 'fresh', 'trio', 'skiptrio', 'skipsmall', 'groupsmall'], ['control', 'shift', 'empty', 'lane', 'late', 'shiftlane', 'pred', 'tail'], ['control', 'noescape', 'twoaddr', 'pairplan'])

path='arch/ARM/ARMMapping.c'
a=(src/path).read_text()
def verify(name):
    root=build/'word'
    line=sp.check_output(['ninja','-C',root,'-t','commands','records'],text=True).splitlines()[-1]
    cmd=shlex.split(line)
    cmd=cmd[cmd.index('&&')+1:]
    cmd=cmd[:cmd.index('&&')]
    cmd[cmd.index('capstone/libcapstone.a')]=str(archive(name).resolve())
    exe=build/('record-'+name)
    cmd[cmd.index('-o')+1]=str(exe.resolve())
    sp.run(cmd,cwd=root,check=True)
    records=''.join(sp.check_output([exe,backend,'samples/'+backend+'-bash.text'],text=True) for backend in ('armel','armhf'))
    (asm/('arm-'+name+'.txt')).write_text(records)
    expected=''.join(l for l in (asm/'records-word.txt').read_text().splitlines(keepends=True) if l.startswith(('armel ','armhf ')))
    assert len(expected.splitlines())==16 and records==expected
for n in ag:
    aa=armcost(a,n)
    assert n=='check' or aa!=a
    obj=compile_one(n,path,aa)
    link(n,[obj])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    verify(n)
    archive(n).unlink()
    snap(n,obj,['ARM_getInstruction','ARM_set_instr_map_data','ARM_init_cs_detail','ARM_check_updates_flags'])
c=(src/arch).read_text()
h=(src/'arch/X86/X86WordDecode.h').read_text()
for n in (x86 if platform.machine()=='x86_64' else arm):
    hh=xcost(h,n)
    assert n=='control' or hh!=h
    obj=compile_one(n,arch,c,hh)
    link(n,[obj])
    if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    archive(n).unlink()
    snap(n,obj,['x32_nextID','x32_nextDetail','x32_nextVector','x32_nextMasked','x32_nextPredicated','x64_nextPredicated','x64_nextParallel'])
