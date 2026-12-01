"""Count direct canonical-row computations in a companion archive and compare full records."""
from pathlib import Path
import hashlib,subprocess as sp
def measure(root,w,src,build,lib,stage,cases,save,domain=False):
    path=src/'arch/X86/X86Mapping.c';orig=path.read_text();archive=hashlib.sha256(lib.read_bytes()).hexdigest()
    def run(*args):return sp.check_output(args,text=True).strip()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    mark='void X86_get_insn_id(cs_struct *h, cs_insn *insn, unsigned int id)';assert orig.count(mark)==1
    s=orig.replace(mark,'unsigned long long probe_counts[4];\n'+mark)
    entry="i = find_insn_h(h, id);" if stage=="base" else "i = id - X86_FIRST_DETAIL_OPCODE;"
    lo=s.index(entry,s.index(mark))
    inject="++probe_counts[0];\n\tprobe_counts[1] += h->x86_insn_lut && id <= h->x86_insn_lut_max;\n\t"
    if stage!='base':inject+="++probe_counts[3];\n\t"
    s=s[:lo]+inject+s[lo:]
    anchor="cs_mode mode = x86_get_bit_mode(h->mode);"
    i=s.index(anchor,s.index(mark))+len(anchor)
    s=s[:i]+"\n\t\t\t++probe_counts[2];"+s[i:]
    pool="sizeof(x86_implicit_effects)" if stage=="packed" else "0UL"
    uniq="ARR_SIZE(x86_implicit_effects)" if stage=="packed" else "0UL"
    s+=r'''
#include <stdio.h>
int verify_mapping(csh handle)
{
    (void)handle;
    for (size_t i=0; i<ARR_SIZE(insns); ++i)
        if ((unsigned)insns[i].id != (unsigned)insns[0].id + i) return 1;
    printf("%zu %zu %zu %zu %zu %u %u\n", ARR_SIZE(insns), sizeof(insn_map_x86),
           sizeof(insns), (size_t)POOL, (size_t)UNIQ, (unsigned)insns[0].id,
           (unsigned)insns[ARR_SIZE(insns)-1].id);
    return 0;
}
'''.replace('POOL',pool).replace('UNIQ',uniq)

    try:
        path.write_text(s+(root/'bridge.c').read_text());rebuild()
        exe=w/'detail-reads';sp.run(['clang','-O2','-I',src/'include',root/'probe.c',lib,'-lm','-o',exe],check=True)
        schema=list(map(int,run(exe,'domain').split()));assert schema[0]==15151 and schema[2]==schema[0]*schema[1] and schema[-1]-schema[-2]+1==schema[0]
        rows={k:list(map(int,run(exe,f,i,b,str(m)).split()))for k,(m,f,i,b)in cases.items()if m in (1,2)}
        assert len(rows)==18;save('detail-loads-'+stage,dict(schema=schema,records=rows))
        if domain:
            so=w/('raw-mapping-'+stage+'.so');sp.run(['clang','-shared','-fPIC','-I',src/'include',root/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so],check=True)
            if stage!='base':
                result=list(map(int,run(w/'detail-domain',w/'raw-mapping-base.so',so).split()))
                assert result[0]==3932160 and result[1]>0
                save('full-mapping-'+stage,result)
    finally:
        path.write_text(orig)
        rel=str(path.relative_to(src))
        assert run('git','-C',src,'hash-object',rel)==run('git','-C',src,'rev-parse',':'+rel)
        run('git','-C',src,'update-index','--refresh');rebuild()
        assert hashlib.sha256(lib.read_bytes()).hexdigest()==archive

