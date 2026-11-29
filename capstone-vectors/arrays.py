from pathlib import Path
import subprocess as sp
kinds=('checked','closed')
def instrument(base,layout):
    cs=base/'cs.c';original=cs.with_suffix('.study-original');original.write_text(cs.read_text()) if not original.exists() else None
    text=original.read_text();start=text.index('size_t CAPSTONE_API cs_disasm(csh');end=text.index('\nCAPSTONE_EXPORT\nvoid CAPSTONE_API cs_free',start)
    body=text[start:end]
    ordered=kinds if layout=='ab' else kinds[::-1]
    declarations=['#include "arch/X86/X86OutputOptions.h"', '#include <stdlib.h>', 'typedef bool (*array_decode)(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *);']
    for kind in ordered:
        for width in (32,64):declarations.append(f'extern bool {kind}_array{width}(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *);')
    guard='''static bool ordinary_x86_array(cs_struct *h)
{
    return h && h->arch == CS_ARCH_X86 &&
           (h->mode == CS_MODE_32 || h->mode == CS_MODE_64) &&
           !X86_OUTPUT_UNSUPPORTED(h, false) && !h->skipdata_setup.callback &&
           h->reg_access == X86_reg_access && h->reg_name == X86_reg_name &&
           h->insn_name == X86_insn_name && h->group_name == X86_group_name &&
           cs_mem_malloc == malloc && cs_mem_calloc == calloc &&
           cs_mem_realloc == realloc && cs_mem_free == free;
}'''
    extras=['\n'.join(declarations),guard,'bool study_array_eligible(csh h) { return ordinary_x86_array((cs_struct *)(uintptr_t)h); }']
    for kind in ordered:
        method=body.replace('cs_disasm(csh','study_'+kind+'(csh',1)
        a=method.index('\tif (!handle)');b=method.index('\thandle->errnum = CS_ERR_OK;',a)
        method=method[:a]+f'''\tif (!ordinary_x86_array(handle))
        return cs_disasm(ud, buffer, size, offset, count, insn);
    array_decode fixed = handle->mode == CS_MODE_32 ?
        {kind}_array32 : {kind}_array64;
'''+method[b:]
        first=method.index('\t\t/* Preserve this selection');last=method.index('\t\tif (handle->detail_opt)',first)
        method=method[:first]+method[last:]
        a=method.index('#ifdef CAPSTONE_X86_BATCH_OUTPUT');b=method.index('\t\tif (CS_DECODE_LIKELY(r))',a)
        method=method[:a]+'\t\tr = fixed(handle, buffer, size, insn_cache, &insn_size);\n'+method[b:]
        extras.append(method)
    cs.write_text(text[:end]+'\n'+'\n'.join(extras)+'\n'+text[end:])
    for width,name in ((32,'X86Vex32Output.c'),(64,'X86Sse64Output.c')):
        path=base/'arch/X86'/name;orig=path.with_suffix('.study-original');orig.write_text(path.read_text()) if not orig.exists() else None
        src=orig.read_text();i=src.index('#if defined(CAPSTONE_X86_PUBLIC_FIXED_RECORD) ||')
        add=f'''bool checked_array{width}(cs_struct *h,const uint8_t *p,size_t n,cs_insn *i,uint16_t *len)
{{
    return decode_insn(h,p,n,i,len,false,true);
}}
'''
        path.write_text(src[:i]+add+src[i:])
        head=src[:i];anchor='#include "X86OutputOptions.h"'
        assert head.count(anchor)==1
        closed=head.replace(anchor,anchor+'\n#undef X86_OUTPUT_UNSUPPORTED\n#define X86_OUTPUT_UNSUPPORTED(h,mismatch) ((mismatch) || (h)->doing_mem)')
        path.with_name(f'study_closed{width}.c').write_text(closed+add.replace(f'checked_array{width}',f'closed_array{width}')+'\n#endif\n#endif\n')

def build(base,b,w,layout):
    import json,shlex
    cmds=json.loads((b/'compile_commands.json').read_bytes());extras=[]
    for bits,name in ((32,'X86Vex32Output.c'),(64,'X86Sse64Output.c')):
        row=next(c for c in cmds if Path(c['file']).name==name)
        src=base/'arch/X86'/f'study_closed{bits}.c';out=w/f'closed{bits}.o';args=shlex.split(row['command']);args[args.index('-c')+1]=str(src);args[args.index('-o')+1]=str(out)
        sp.run(args,cwd=row['directory'],check=True);extras.append(out)
    sp.run(['cmake','--build',b,'--target','capstone_static','--parallel','4'],check=True)
    return extras if layout=='ab' else extras[::-1]
