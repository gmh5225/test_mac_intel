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
def common(s,n):
    i=s.index('enum { tail = offsetof(cs_detail, x86)')
    j=s.index('memset(out, 0, offsetof(cs_detail, x86));',i)
    k=s.index('return;',j)
    if 'stage' in n:
        s=s[:j]+'''uint64_t low, mid, group;
        uint16_t last_write;
        memcpy(&low,record->regs_read,8);
        memcpy(&mid,in+offsetof(cs_word_detail,regs_read_count),8);
        memcpy(&last_write,in+offsetof(cs_word_detail,regs_read_count)+8,2);
        memcpy(&group,in+offsetof(cs_word_detail,regs_write_count),8);
        memset(out,0,offsetof(cs_detail,x86));
        memcpy(out,&low,8);
        memcpy(out+writes,&mid,8);
        memcpy(out+writes+8,&last_write,2);
        memcpy(out+groups,&group,8);
        memcpy(out+tail,&last,8);
        '''+s[k:]
    if 'pieces' in n:
        s=s[:i]+'''if(block && read_end==8 && writes==40 && write_end==50 && groups==136 && group_end==144 && count==153 && end==155 && offsetof(cs_detail,x86)==160) {
        uint64_t lo,middle,gr;uint16_t edge,counts;
        memcpy(&lo,record->regs_read,8);
        memcpy(&middle,in+offsetof(cs_word_detail,regs_read_count),8);
        memcpy(&edge,in+offsetof(cs_word_detail,regs_read_count)+8,2);
        memcpy(&gr,in+offsetof(cs_word_detail,regs_write_count),8);
        memcpy(&counts,in+offsetof(cs_word_detail,groups_count),2);
        const uint64_t z[20]={lo,0,0,0,0,middle,edge,0,0,0,0,0,0,0,0,0,0,gr,0,(uint64_t)counts<<8};
        memcpy(out,z,sizeof z);
        return;
    }
    '''+s[i:]
    if 'lanes' in n or 'laneblock' in n:
        p='''#if defined(WORD_SSE2)
    if(block && read_end==8 && writes==40 && write_end==50 && groups==136 && group_end==144 && count==153 && end==155 && offsetof(cs_detail,x86)==160) {
        const __m128i lo=_mm_loadl_epi64((const __m128i*)record->regs_read);
        const __m128i head=_mm_slli_si128(_mm_loadl_epi64((const __m128i*)(in+offsetof(cs_word_detail,regs_read_count))),8);
        const __m128i edge=_mm_cvtsi32_si128(record->regs_write[3]);
        const __m128i gr=_mm_slli_si128(_mm_loadl_epi64((const __m128i*)(in+offsetof(cs_word_detail,regs_write_count))),8);
        uint16_t counts;
        memcpy(&counts,in+offsetof(cs_word_detail,groups_count),2);
        const __m128i pair=_mm_slli_si128(_mm_cvtsi32_si128(counts),9);
        const __m128i zero=_mm_setzero_si128();
        _mm_storeu_si128((__m128i*)out,lo);
        _mm_storeu_si128((__m128i*)(out+16),zero);
        _mm_storeu_si128((__m128i*)(out+32),head);
        _mm_storeu_si128((__m128i*)(out+48),edge);
        memset(out+64,0,64);
        _mm_storeu_si128((__m128i*)(out+128),gr);
        _mm_storeu_si128((__m128i*)(out+144),pair);
        return;
    }
#endif
    '''
        if 'laneblock' in n:
            p='\n'.join(line for line in p.split('\n') if 'const __m128i head=' not in line and 'const __m128i zero=' not in line)
            p=p.replace('_mm_storeu_si128((__m128i*)(out+16),zero);','memset(out+16,0,24);').replace('_mm_storeu_si128((__m128i*)(out+32),head);','memcpy(out+40,in+offsetof(cs_word_detail,regs_read_count),8);')
        s=s[:i]+p+s[i:]
    return s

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

def rows(a,n):
    if 'inline' in n or 'short' in n:
        a=a.replace('defined(PPC_MIXED_SHORT_METADATA) && !defined(CAPSTONE_DIET)', '(defined(PPC_MIXED_SHORT_METADATA) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)) && !defined(CAPSTONE_DIET)')
        a=a.replace('__attribute__((noinline, nouwtable, section(".cs_ppc_short_metadata_text")))','''#ifdef PPC_MIXED_SHORT_METADATA
__attribute__((noinline, nouwtable, section(".cs_ppc_short_metadata_text")))
#endif''')
        a=a.replace('#ifdef PPC_MIXED_SHORT_METADATA\n\t\tPPC_set_short_metadata(MI);','#if defined(PPC_MIXED_SHORT_METADATA) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)\n\t\tPPC_set_short_metadata(MI);')
        if 'inline' in n:
            a=a.replace('static void PPC_set_short_metadata(MCInst *MI)\n{\n\tcs_detail *detail = MI->flat_insn->detail;\n\tconst insn_map *row = &ppc_insns[MCInst_getOpcode(MI)];','static inline void PPC_set_short_metadata(MCInst *MI,const insn_map *row)\n{\n\tcs_detail *detail = MI->flat_insn->detail;').replace('PPC_set_short_metadata(MI);','PPC_set_short_metadata(MI,row);')
    if 'needed' in n:
        a=a.replace('map_implicit_reads(MI, ppc_insns);','if(row->regs_use[0]) map_implicit_reads(MI, ppc_insns);').replace('map_implicit_writes(MI, ppc_insns);','if(row->regs_mod[0]) map_implicit_writes(MI, ppc_insns);').replace('map_groups(MI, ppc_insns);','if(row->groups[0]) map_groups(MI, ppc_insns);')
    return ppc(a,n)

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

def scans(c,m,n):
    c,m=mixed(c,m,n)
    if 'four' in n:
        c=c.replace('fill_insn_without_text(insn, 0, code, true);','''if(length==4){
              memcpy(insn->bytes,code,4);
              insn->mnemonic[0]=insn->op_str[0]=0;
            } else fill_insn_without_text(insn,0,code,true);''',1)
        c=c.replace('fill_insn_without_text(insn, MCInst_getOpcodePub(&mci), code,\n\t\t\t\t       false);','''if(insn->size==4) {
            memcpy(insn->bytes,code,4);
            insn->mnemonic[0]=insn->op_str[0]=0;
            if (MCInst_getOpcodePub(&mci)) insn->id=MCInst_getOpcodePub(&mci);
        }else fill_insn_without_text(insn, MCInst_getOpcodePub(&mci),code,false);''')
    return c,m

detail,power,scanv=(['stage', 'pieces', 'lanes', 'laneblock'], ['needed', 'short', 'inline', 'inlinedefaults', 'neededwrites', 'inlinedefaultswrites'], ['copyonly', 'four', 'fusecopy', 'fusecopyonly', 'fusefour'])

if platform.machine()=='x86_64':
    c=(src/arch).read_text()
    f=(src/'WordTemplateOutput.h').read_text()
    for n in ['control']+detail:
        ff=common(f,n)
        assert n=='control' or ff!=f
        cc=c.replace('#include "../../WordTemplateOutput.h"',ff)
        obj=compile_one(n,arch,cc)
        link(n,[obj])
        if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
        snap(n,obj,['x64_nextWide','x64_rareWide'])
path='arch/PowerPC/PPCMapping.c'
a=(src/path).read_text()
for n in ['ppccheck']+power:
    aa=rows(a,n)
    assert n=='ppccheck' or aa!=a
    obj=compile_one(n,path,aa)
    link(n,[obj])
    if n=='ppccheck':assert (build/'world-ppccheck').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['PPC_getInstruction','PPC_map_detail','PPC_init_cs_detail','PPC_set_instr_map_data','PPC_set_short_metadata'])
c=(src/'cs.c').read_text()
m=(src/'MCInstStorage.c').read_text()
for n in ['check']+scanv:
    cc,mm=scans(c,m,n)
    assert n=='check' or cc!=c
    obj=compile_one(n,'cs.c',cc)
    obj2=compile_one(n,'MCInstStorage.c',mm)
    link(n,[obj,obj2])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    snap(n,obj,['cs_decode_full_insn','cs_decode_full_insn_body'])
