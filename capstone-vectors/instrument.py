import json,hashlib,shlex,subprocess as sp
from pathlib import Path

def build(r,w,base,build,lib,ice,flags,save):
    def run(*a,**kw):sp.run(a,check=True,**kw)
    cmds=json.loads((build/'compile_commands.json').read_bytes());objs=[];declarations=[]
    h=r/'next.inc'
    for bits,unit in [(32,'X86Vex32Output.c'),(64,'X86Sse64Output.c')]:
        row=next(v for v in cmds if Path(v['file']).name==unit);f=Path(row['file'])
        orig=f.read_text();anchor='#include "X86OutputOptions.h"'
        for kind in ('inner','checked','hoisted','extent'):
            symbol=kind+str(bits);src=f.with_name('study_'+symbol+'.c')
            src_text=orig[:orig.index('#if defined(CAPSTONE_X86_PUBLIC_FIXED_RECORD) || defined(CAPSTONE_X86_DIRECT_PUBLIC_RECORD)')]
            gate='''
#include <stdlib.h>
static inline bool admit_run(cs_struct *h)
{
    return h->arch==CS_ARCH_X86 && h->mode==MODE && !X86_OUTPUT_UNSUPPORTED(h,false) &&
           h->reg_access==X86_reg_access && cs_mem_malloc==malloc && cs_mem_calloc==calloc &&
           cs_mem_realloc==realloc && cs_mem_free==free;
}
'''.replace('MODE','CS_MODE_'+str(bits))
            if kind=='extent':
                gate+='''
static bool admit_closed(cs_struct *h)
{
    return h && admit_run(h) && !h->skipdata_setup.callback &&
           h->reg_name==X86_reg_name && h->insn_name==X86_insn_name &&
           h->group_name==X86_group_name;
}
#undef X86_OUTPUT_UNSUPPORTED
#define X86_OUTPUT_UNSUPPORTED(h,mismatch) ((mismatch) || (h)->doing_mem)
'''
            if kind=='hoisted':gate+='#undef X86_OUTPUT_UNSUPPORTED\n#define X86_OUTPUT_UNSUPPORTED(h,mismatch) (mismatch)\n'
            tail=''
            if kind!='inner':
                assert src_text.count(anchor)==1
                src_text=src_text.replace(anchor,anchor+'\n'+gate)
                if kind=='extent':
                    tail+=f'''bool enter_extent{bits}(csh h) {{ return admit_closed((cs_struct *)(uintptr_t)h); }}
bool step_extent{bits}(csh h,const uint8_t **p,size_t *n,uint64_t *ip,cs_insn *z,bool *allowed)
{{
    return *allowed ? cs_disasm_iter_core(h,p,n,ip,z) : X86_disasmIterText(h,p,n,ip,z);
}}
'''
                    declarations.append('extern "C" bool enter_extent'+str(bits)+'(csh);')
                else:
                    tail+=f'#define RUN_TRY tryOutput{bits}\n#define RUN_MISS X86_decodeOutputMiss{bits}\n#define RUN_PUBLIC_NEXT step_{symbol}\n'+h.read_text()
            for name in (['span_'+symbol] if kind=='inner' else ['span_'+symbol,'step_'+symbol]):
                params='csh,const uint8_t *,size_t,uint64_t,cs_insn *,unsigned,MeasuredTotal *'if name.startswith('span')else 'csh,const uint8_t **,size_t *,uint64_t *,cs_insn *,bool *'
                declarations.append('extern "C" '+('void'if name.startswith('span')else 'bool')+' '+name+'('+params+');')
            span=(r/'span.inc').read_text().replace('    const uint8_t *p=bytes;', '    bool eligible=false;\n    const uint8_t *p=bytes;')
            if kind=='inner':span=span.replace('    bool eligible=false;\n','')
            nex='cs_disasm_iter_core' if kind=='inner'else 'run_next(a,b,c,d,e,&eligible)'
            if kind=='extent':
                base_span=(r/'span.inc').read_text()
                for suffix,nxt in [('default','cs_disasm_iter_core'),('other','X86_disasmIterText')]:
                    tail+='#define MEASURE_SPAN static_'+suffix+symbol+'\n#define MEASURE_NEXT '+nxt+'\n'+base_span
                tail+=f'void span_{symbol}(csh h,const uint8_t *p,size_t n,uint64_t ip,cs_insn *ins,unsigned mode,struct measure_record_total *out) {{ if (enter_extent{bits}(h)) static_default{symbol}(h,p,n,ip,ins,mode,out); else static_other{symbol}(h,p,n,ip,ins,mode,out); }}\n'
            else:
                tail+='#define MEASURE_SPAN span_'+symbol+'\n#define MEASURE_NEXT'+(' '+nex if kind=='inner'else '(a,b,c,d,e) '+nex)+'\n'+span
            src.write_text(src_text+tail+'\n#endif\n#endif\n')
            cmd=shlex.split(row['command']);obj=w/(symbol+'.o');cmd[cmd.index('-o')+1]=str(obj);cmd[cmd.index('-c')+1]=str(src);run(*cmd,cwd=row['directory']);objs.append(obj)
    driver=(r/'driver.cpp').read_text();anchor='static double process_cpu_ns()'
    decl='struct MeasuredTotal {uint64_t count,rejected,boundaries,values;};\n'+'\n'.join(declarations)+'\n'
    driver=driver.replace(anchor,decl+anchor)
    anchor='&& engine!="fast") return 6;';assert driver.count(anchor)==1
    kinds=['inner','checked','hoisted','extent']
    driver=driver.replace(anchor,'&& engine!="fast" '+''.join('&& engine!="'+k+'" 'for k in kinds)+') return 6;')
    anchor='        else iced_run(';assert driver.count(anchor)==1
    extra=[]
    for k in kinds:
        extra.append('        else if(engine=="'+k+'"){ MeasuredTotal v; auto fn=bits==32?span_'+k+'32:span_'+k+'64; fn(handle,bytes.data()+f.offset,f.size,f.ip,insn,mode,&v); row.instructions=v.count;row.rejected=v.rejected;row.boundaries=v.boundaries;row.values=v.values;}')
    driver=driver.replace(anchor,'\n'.join(extra)+'\n'+anchor)
    (w/'scope.cpp').write_text(driver)
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'scope.cpp','-o',w/'scope.o')
    src=(r/'trace.cpp').read_text().replace('/* STEP_DECLARATIONS */','\n'.join(s for s in declarations if ' step_' in s or ' enter_extent' in s))
    (w/'trace.cpp').write_text(src);run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include','-c',w/'trace.cpp','-o',w/'trace.o')
    images={}
    run('clang++',w/'trace.o',*objs,lib,*flags,'-o',w/'trace')
    if ice is None:return
    for tag,ordered in [('ab',objs),('ba',list(reversed(objs)))]:
        f=w/tag;run('clang++',w/'scope.o',*ordered,lib,ice,*flags,'-o',f);images[tag]=hashlib.sha256(f.read_bytes()).hexdigest()
    assert images['ab']!=images['ba']
    save('scope-images',dict(images=images,archive=hashlib.sha256(lib.read_bytes()).hexdigest(),objects={p.stem:hashlib.sha256(p.read_bytes()).hexdigest()for p in objs}))

