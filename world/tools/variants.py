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
def snap(n,obj,symbols):
    out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
    (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in symbols)))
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

def projected(c,h,f,n):
    if 'defer' in n:
        f=f.replace('code[parts->immediate_at]','(code ? code[parts->immediate_at] : 0)')
        h=h.replace('X86_FUNCTION(split)(tables, code, bytes, at, root, prefixes, parts);','X86_FUNCTION(split)(tables, direct ? NULL : code, bytes, at, root, prefixes, parts);')
        c=c.replace('#include "X86WordTemplate.h"',f+'\n#include "X86WordTemplate.h"')
    if 'onlylive' in n:
        h=h.replace('if (writer != X86_PLAIN && writer != X86_MEMORY_PAIR)','if (writer != X86_PLAIN && writer != X86_MEMORY_PAIR && (writer != X86_DIRECT || record->number != offsetof(cs_detail,x86) + offsetof(cs_x86,operands) + CS_WORD_COPIED_OPERANDS*sizeof(cs_x86_op)))')
    if 'late' in n:
        h=vex(h,'late')
    return c,h

def pointer(h,n):
    i=h.index('if (CS_DECODE_UNLIKELY(detail && !handle->detail_opt))')
    j=h.index('#endif',i)
    body='cs_disasm_iter_body(handle, code, size, address, insn, allow_scan)'
    seg=h[i:j]
    if n=='restore':
        seg=seg.replace('if (CS_DECODE_UNLIKELY(insn->detail != detail))\n\t\t','')
    if n=='nonnull':
        seg=seg.replace('if (CS_DECODE_UNLIKELY(insn->detail != detail))','if (detail || insn->detail)')
    if n=='byoption':
        seg=seg.replace('detail && !handle->detail_opt','!handle->detail_opt && detail')
    if n=='separate':
        seg='''if (!detail) {
        r = '''+body+''';
        if(CS_DECODE_UNLIKELY(insn->detail != NULL)) insn->detail = NULL;
        return r;
    }
    if(CS_DECODE_UNLIKELY(!handle->detail_opt)) insn->detail = NULL;
    r = '''+body+''';
    insn->detail = detail;
'''
    if n=='retained':
        seg='''if (CS_DECODE_UNLIKELY(detail && !handle->detail_opt)) {
        insn->detail = NULL;
        r = '''+body+''';
        insn->detail = detail;
        return r;
    }
    '''+seg[seg.index('r = cs_disasm_iter_body'):]
    if n=='saved':
        seg=seg.replace('detail && !handle->detail_opt','!handle->detail_opt').replace('if (CS_DECODE_UNLIKELY(insn->detail != detail))\n\t\t','')
    return h[:i]+seg+h[j:]

def ppc(a,n):
    if 'defaults' in n:
        i=a.index('PPC_get_detail(MI)->bc.bi = UINT8_MAX;')
        j=a.index('\n}',i)
        s='\n'.join(x.strip().replace('PPC_get_detail(MI)->bc.', '.').replace(';',',') for x in a[i:j].splitlines())
        a=a[:i]+'''static const ppc_bc defaults = {
    '''+s+'''
    };
    memcpy(&PPC_get_detail(MI)->bc,&defaults,sizeof(defaults));'''+a[j:]
    if 'writes' in n:
        a=a.replace('\n\t\tPPC_check_updates_cr0(MI);','\n\t\tif (get_detail(MI)->regs_write_count) PPC_check_updates_cr0(MI);')
    if 'empty' in n:
        i=a.index('const ppc_insn_form form = row->suppl_info.ppc.form;')
        j=a.index('PPC_get_detail(MI)->format = form;',i)
        a=a[:i]+'''const ppc_insn_form form = row->suppl_info.ppc.form;
    if ((get_detail(MI)->regs_write_count || ppc_is_b_form(form) || form==PPC_INSN_FORM_XLFORM_2) && detail_is_set(MI)){
        PPC_add_branch_predicates(MI,Bytes,BytesLen,form);
        PPC_check_updates_cr0(MI);
    }
    '''+a[j:]
    return a

ptr,pp,proj=(['restore', 'nonnull', 'byoption', 'separate', 'retained', 'saved'], ['defaults', 'writes', 'empty', 'defaultsempty'], ['defer', 'onlylive', 'deferonlylive', 'deferlate'])

c=(src/arch).read_text()
h=(src/'arch/X86/X86WordDecode.h').read_text()
f=(src/'arch/X86/X86WordFields.h').read_text()
for n in ['control']+proj:
    cc,hh=projected(c,h,f,n)
    assert n=='control' or hh!=h
    obj=compile_one(n,arch,cc,hh)
    link(n,[obj])
    if n=='control': assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['x64_nextWide','x64_rareWide'])
path='arch/X86/X86DisassemblerDecoder.c'
it=(src/'cs_disasm_internal.h').read_text()
c=(src/path).read_text()
for n in ['check']+ptr:
    hh=pointer(it,n)
    assert n=='check' or hh!=it
    cc=c.replace('#include "../../cs_disasm_internal.h"',hh)
    assert cc!=c
    obj=compile_one(n,path,cc)
    link(n,[obj])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['disasmIterOtherArch','cs_disasm_iter_default'])
path='arch/PowerPC/PPCMapping.c'
a=(src/path).read_text()
for n in ['ppccheck']+pp:
    aa=ppc(a,n)
    assert n=='ppccheck' or aa!=a
    obj=compile_one(n,path,aa)
    link(n,[obj])
    if n=='ppccheck':assert (build/'world-ppccheck').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['PPC_getInstruction','PPC_map_detail','PPC_init_cs_detail','PPC_set_instr_map_data'])
