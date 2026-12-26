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
def vex(h,n):
    if 'front' in n:
        i=h.index('const x86_word_row *row = X86_FUNCTION( \\',h.index('#define X86_DEFINE_NEXT'))
        j=h.index('if (X86_WIDE && !row &&',i)
        s=h[i:j].replace('const x86_word_row *row =','row =').rstrip()
        k=h.index('if (WORD_LIKELY(row))',j)
        h=h[:i]+'''const x86_word_row *row = NULL; \\
            '''+h[j:k].replace('if (X86_WIDE && !row &&','if (X86_WIDE &&')+'else { \\\n                 '+s+'\n             } \\\n            '+h[k:]
    if 'late' in n:
        a=h.index('X86_FUNCTION(put_detail)')
        b=h.index('X86_FUNCTION(emit)',a)
        h=h[:a]+h[a:b].replace('if (!special)', 'if (!special && writer != X86_MEMORY_PAIR)')+h[b:]
    if 'bits' in n:
        a=h.index('const unsigned selector =',h.index('X86_FUNCTION(parse_vex)'))
        b=h.index('const unsigned index',a)
        h=h[:a]+'''const unsigned selector = (third & 7) | ((third >> 4) & 8) | ((bytes & 0xc000)==0xc000 ? 0u : 16u);
        '''+h[b:]
        h=h.replace('const uint32_t three = code[0] == 0xc4, at = 2 + three;', '''const uint32_t three = code[0] == 0xc4, at = 2 + three;''')
        h=h.replace('uint64_t bytes;\n\tmemcpy(&bytes, code + at, 8);\n\tif (direct)', '''uint64_t bytes;
    if (direct) {
        memcpy(&bytes, code, 8);
        bytes >>= at * 8;
    } else memcpy(&bytes, code + at, 8);
    if (direct)''')
    if 'three' in n:
        a=h.index('X86_FUNCTION(parse_vex) \\',h.index('#define X86_DEFINE_NEXT'))
        b=h.index('if ((choice &',a)
        s=h[a:b].rstrip()
        h=h[:a]+'''if (at[0]==0xc4) { \\
                    '''+s+'''\n                } else { \\
                    '''+s+'''\n                } \\
                '''+h[b:]
    if 'disp' in n:
        a=h.index('to = X86_FUNCTION(put_number)(to, (uint64_t)disp,',h.index('X86_FUNCTION(emit)'))
        b=h.index('to = word_put_text(to, texts, p[5]',a)
        h=h[:a]+'''if(disp || X86_FUNCTION(is_absolute)(parts))
            '''+h[a:b]+h[b:]
    if 'pair' in n:
        a=h.index('to = word_put_text(to, texts, p[5].value.base);')
        b=h.index('} else if (writer == X86_GENERAL',a)
        h=h[:a]+'''const cs_word_text *last = texts + p[5].value.base;
        word_copy(to, (const char*)last, sizeof(*last));
        memset(to + sizeof(*last)-1,0,fragment-sizeof(*last)+1);
    '''+h[b:]
    if 'slots' in n:
        a=h.index('const bool special = writer == X86_GENERAL;',h.index('X86_FUNCTION(put_detail)'))
        b=h.index('memcpy(patches, record->value',a)
        c=h.index('} while (0)',b)
        part=h[b:c]
        h=h[:b]+part.replace('const uint32_t slot = X86_LANE(slots, i);','const uint32_t slot = X86_LANE(slots, i);')+h[c:]
        a=h.index('if (output == X86_DETAIL && WORD_LIKELY(insn->detail',h.index('X86_FUNCTION(emit)'))
        b=h.index('uint32_t slots[3];',a);c=h.index('to = word_put_text',b)
        h=h[:a]+'''uint32_t slots[3];
    if (writer==X86_MEMORY_PAIR)memcpy(slots,row->slot,sizeof(slots));
    '''+h[a:b]+h[c:]
    return h
def mixed(c,m,n):
    if 'inline' in n or 'fuse' in n:
        start=m.index('#include "arch/AArch64')
        tail=m.index('/* The same built-in',start)
        pre=m[start:tail]
        func=m[m.index('CAPSTONE_INTERNAL bool MCInst_Uses',tail):m.rindex('#endif')]
        if 'inline' in n:
            c=c.replace('#include "cs_disasm_internal.h"','#include "cs_disasm_internal.h"\n'+pre+func.replace('CAPSTONE_INTERNAL bool MCInst_Uses','static inline __attribute__((always_inline)) bool Local_Uses')).replace('MCInst_UsesConstructedOperands(handle);','Local_UsesConstructedOperands(handle);')
        if 'fuse' in n:
            proto='unsigned local_scan(const cs_struct *handle,const uint8_t *code,size_t size,uint16_t *length,bool scan)'
            func=func.replace('bool MCInst_UsesConstructedOperands(const cs_struct *handle)',proto)
            for k,v in [('ARM','ARM_scanID(handle,code,size,length)'),('AARCH64','size>=4 && handle->mode==CS_MODE_ARM?AArch64_scanID(code):0'),('PPC','size>=4 && handle->mode==CS_MODE_64?PPC_scanID(code):0'),('RISCV','RISCV_scanID(handle,code,size,length)')]:
                a=func.index('return handle',func.index('case CS_ARCH_'+k+':'));b=func.index(';',a)
                func=func[:a]+'if (!('+func[a+7:b]+'))return ~0u;\n        return scan ? ('+v+') : 0'+func[b:]
            func=func.replace('return false;', 'return ~0u;')
            m=m[:m.rindex('#endif')]+func+m[m.rindex('#endif'):]
            a=c.index('const bool constructed = handle->arch != CS_ARCH_X86')
            b=c.index('if (id) {',a)
            c=c[:a]+'CAPSTONE_INTERNAL '+proto+''';
    uint16_t length=4;
    const unsigned id=handle->arch != CS_ARCH_X86 ? local_scan(handle,code,size,&length,handle->no_text && !handle->detail_opt && !insn->detail) : ~0u;
    const bool constructed=id!=~0u;
    if (constructed) {
        '''+c[b:]
    if 'copy' in n:
        i=c.index('fill_insn_without_text(insn, 0, code, true);',c.index('id = ARM_scanID' if 'fuse' not in n else 'const unsigned id=handle'))
        h='''if (length==4) memcpy(insn->bytes,code,4);
            else memcpy(insn->bytes,code,2);
            insn->mnemonic[0]=insn->op_str[0]=0;'''
        c=c[:i]+h+c[i+len('fill_insn_without_text(insn, 0, code, true);'):]
    if 'only' in n:
        c=c.replace('fill_insn_without_text(insn, MCInst_getOpcodePub(&mci), code,\n\t\t\t\t       false);','''if(constructed && (insn->size==4 || insn->size==2)) {
            if(insn->size==4)memcpy(insn->bytes,code,4);else memcpy(insn->bytes,code,2);
            insn->mnemonic[0]=insn->op_str[0]=0;
            if (MCInst_getOpcodePub(&mci)) insn->id=MCInst_getOpcodePub(&mci);
        }else fill_insn_without_text(insn, MCInst_getOpcodePub(&mci),code,false);''')
    return c,m

ds,gs=(['front', 'bits', 'three', 'pair', 'slots', 'late', 'disp', 'frontbits', 'frontpair', 'bitspair'], ['copy', 'copyonly', 'fuse', 'fusecopy'])

def snap(n,obj,symbols):
    out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
    (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in symbols)))
def merge(h,n):
    if 'three' in n:
        # Keep the source of truth for the prefix form explicit. Fold it on the direct route.
        a=h.index('const uint32_t three = code[0] == 0xc4, at = 2 + three;')
        k=h.rindex('uint16_t *choice_out)',0,a)
        h=h[:k]+'''uint16_t *choice_out, bool three)
{
    const uint32_t at = 2 + three;'''+h[a+len('const uint32_t three = code[0] == 0xc4, at = 2 + three;'):]
        h=h.replace('NULL, NULL))','NULL, NULL, code[0] == 0xc4))',1)
        a=h.index('X86_FUNCTION(parse_vex) \\',h.index('#define X86_DEFINE_NEXT'))
        b=h.index('if ((choice &',a)
        s=h[a:b].rstrip().rstrip(chr(92)).rstrip()
        h=h[:a]+'''if (at[0]==0xc4) \\
                    '''+s.replace('&choice);','&choice, true);')+''' \\
                else \\
                    '''+s.replace('&choice);','&choice, false);')+''' \\
                '''+h[b:]
    if 'late' in n:
        h=vex(h,'late')
    if 'slots' in n:
        h=vex(h,'slots')
    if 'lead' in n:
        h=h.replace('const uint32_t root = (X86_MAP_VEX_0F + map - 1) << 8 | code[at];','''const uint32_t opcode = three ? code[3] : code[2];
    const uint32_t root = (X86_MAP_VEX_0F + map - 1) << 8 | opcode;''').replace('memcpy(&bytes, code + at, 8);\n\tif (direct)', '''if (three) memcpy(&bytes, code+3, 8);
    else memcpy(&bytes, code+2, 8);
    if (direct)''')
    if 'shorter' in n:
        a=h.index('if (!special)',h.index('enum { spare_head'))
        b=h.index('/* Unused patches',a)
        h=h[:a]+h[a:b].replace('if (!special)', 'if (!special && !compact)')+h[b:]
    return h

def finish(c,n):
    if 'chunk' in n or 'extent' in n:
        i=c.index('if (stream_length_valid) {',c.index('const char *operands = CS_SPLIT_TEXT'))
        j=c.index('const size_t length = MIN(extent',i)
        if 'chunk' in n:
            k=c.index('// we might have customized mnemonic',j)
            c=c[:i]+'''const size_t extent = strlen(operands);
    const size_t length = MIN(extent,sizeof(insn->op_str)-1);
    memcpy(insn->op_str,operands,length);

    '''+c[k:]
        else:
            c=c[:i]+'''{
        const size_t extent = strlen(operands);
        '''+c[j:]
            i=c.index('} else {\n\t\tfor (off = 0; operands[off]',i)
            j=c.index('// we might have customized mnemonic',i)
            c=c[:i]+'''}
    '''+c[j:]
    if 'exact' in n:
        c=c.replace('uint16_t copy_size = copy_insn_bytes(insn, code, false);','''uint16_t copy_size=insn->size;
    if(copy_size==4)memcpy(insn->bytes,code,4);
    else if(copy_size==2)memcpy(insn->bytes,code,2);
    else copy_size=copy_insn_bytes(insn,code,false);''',1)
    if 'quad' in n:
        c=c.replace('uint16_t copy_size = copy_insn_bytes(insn, code, false);','''uint16_t copy_size=insn->size;
    if(copy_size==4)memcpy(insn->bytes,code,4);
    else copy_size=copy_insn_bytes(insn,code,false);''',1)
    if 'copy' in n:
        c=mixed(c,'','copy')[0]
    return c

def a64init(a,n):
    if n=='defaults':
        a=a.replace('#if (defined(CAPSTONE_AARCH64_INIT_CONSTRUCTED_OPERANDS) ||', '#if (defined(CAPSTONE_MIXED_NATIVE_OPERANDS) || defined(CAPSTONE_AARCH64_INIT_CONSTRUCTED_OPERANDS) ||',1)
    if n in ('fold','defaultsFold'):
        if n=='defaultsFold':a=a64init(a,'defaults')
        i=a.index('if (detail_is_set(MI)) {',a.index('AArch64_LLVM_printInstruction(MI, O, info);'))
        j=a.index('AArch64_check_updates_flags(MI);',i)
        k=a.index('#ifdef CAPSTONE_USE_ALIAS_TRIE',j)
        a=a[:j]+'''if (detail_is_set(MI)) {
        AArch64_check_updates_flags(MI);
        AArch64_add_sysreg_alias_access(MI);
    }
'''+a[k:]
        i=a.index('AArch64_add_not_defined_ops(MI, O);')
        j=a.index('\n}',i)
        a=a[:i]+'if (detail_is_set(MI)) {\n        '+a[i:j]+'\n    }'+a[j:]
    return a

force,finishers,sets=(['three', 'threelate', 'threeslots', 'lead', 'late', 'shorter'], ['chunk', 'extent', 'exact', 'quad', 'exactextent', 'exactcopy', 'chunkcopy'], ['defaults', 'fold', 'defaultsFold'])

if platform.machine()=='x86_64':
    c=(src/arch).read_text()
    h=(src/'arch/X86/X86WordDecode.h').read_text()
    for n in ['control']+force:
        hh=merge(h,n)
        if n!='control':assert hh!=h
        obj=compile_one(n,arch,c,hh)
        link(n,[obj])
        if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
        snap(n,obj,['x64_nextWide','x64_rareWide'])
path='arch/AArch64/AArch64Mapping.c'
a=(src/path).read_text()
c=(src/'cs.c').read_text()
for n in ['check']+finishers+sets:
    cc,aa=finish(c,n),a64init(a,n)
    assert n=='check' or (cc,aa)!=(c,a)
    obj=compile_one(n,'cs.c',cc)
    obj2=compile_one(n,path,aa) if aa!=a or n=='check' else None
    link(n,[obj,obj2] if obj2 else [obj])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['cs_decode_full_insn','cs_decode_full_insn_body','fill_insn'])
    if obj2:snap(n+'-a',obj2,['AArch64_printer','AArch64_init_cs_detail','AArch64_getInstruction'])
