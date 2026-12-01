"""Count wide-row reads in a companion archive and compare poisoned records with the original mapping."""
from pathlib import Path
import hashlib,subprocess as sp
def measure(root,w,src,build,lib,stage,cases,save,domain=False):
    path=src/'arch/X86/X86Mapping.c';orig=path.read_text();archive=hashlib.sha256(lib.read_bytes()).hexdigest()
    def run(*args):return sp.check_output(args,text=True).strip()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    mark='void X86_get_insn_id(cs_struct *h, cs_insn *insn, unsigned int id)';assert orig.count(mark)==1
    s=orig.replace(mark,'unsigned long long probe_counts[4];\n'+mark)
    anchor='cs_mode mode = x86_get_bit_mode(h->mode);';i=s.index(anchor,s.index(mark))+len(anchor)
    injection='''
            ++probe_counts[0];
            probe_counts[1] += h->x86_insn_lut && id <= h->x86_insn_lut_max;
            const bool empty_pair=!(x86_mapping_counts[i] & 0x3ff) && id != X86_RDTSC && id != X86_RDTSCP;
            probe_counts[2] += empty_pair;'''
    if stage=='empty':injection+='\n            probe_counts[3] += 2U * empty_pair;'
    s=s[:i]+injection+s[i:]
    s+='''
#include <stdio.h>
int verify_mapping(csh handle)
{
    (void)handle;
    unsigned empty=0;
    for (size_t i=0;i<ARR_SIZE(insns);++i) {
        if (x86_mapping_counts[i] & 0x3ff) continue;
        for (size_t k=0;k<ARR_SIZE(insns[i].regs_use);++k) if (insns[i].regs_use[k]) return 1;
        for (size_t k=0;k<ARR_SIZE(insns[i].regs_mod);++k) if (insns[i].regs_mod[k]) return 2;
        ++empty;
    }
    printf("%zu %u\\n",ARR_SIZE(insns),empty);
    return 0;
}
'''
    try:
        path.write_text(s+(root/'bridge.c').read_text());rebuild()
        exe=w/'detail-reads';sp.run(['clang','-O2','-I',src/'include',root/'probe.c',lib,'-lm','-o',exe],check=True)
        schema=list(map(int,run(exe,'domain').split()));assert schema[1]>0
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

