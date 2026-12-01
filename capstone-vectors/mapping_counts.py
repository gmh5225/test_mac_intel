from pathlib import Path
import subprocess as sp
def one(s,a,b):assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
wrapper=r'''
#include <stdio.h>
int verify_mapping(csh handle)
{
    const cs_struct *h = (const cs_struct *)handle;
    cs_struct partial = *h, empty = *h;
    partial.x86_insn_lut_max = h->x86_insn_lut_max / 2;
    empty.x86_insn_lut = NULL;
    unsigned int i = 0, tests = 0;
    for (unsigned int t = 0; t < 65540; ++t) {
        const unsigned int id = t < 65536 ? t : ~0U - (t - 65536);
        while (i < ARR_SIZE(insns) && insns[i].id < id)
            ++i;
        const unsigned int expected = i < ARR_SIZE(insns) && insns[i].id == id ? i : ~0U;
        const unsigned int observed[] = {
            find_insn(id), find_insn_h((cs_struct *)h, id), find_insn_h(&partial, id),
            find_insn_h(&empty, id), find_insn_h(NULL, id)
        };
        for (unsigned int j=0; j<ARR_SIZE(observed); ++j) {
            if (observed[j] != expected) {
                fprintf(stderr,"different mapping id=%u case=%u have=%u want=%u\n", id,j,observed[j],expected);
                return 13;
            }
            ++tests;
        }
    }
    printf("%u %zu %u\n",tests,ARR_SIZE(insns),h->x86_insn_lut_max);
    return 0;
}
'''
def instrument(s,stage):
    a='unsigned int find_insn(unsigned int id)\n{'
    s=one(s,a,'unsigned long long probe_counts[4];\n'+a+'\n\t++probe_counts[0];')
    a='\t\tm = (left + right) / 2;';s=one(s,a,'\t\t++probe_counts[1];\n'+a)
    if stage=='bounded':
        a='\tif (insns[left].id == id)';s=one(s,a,'\t++probe_counts[2];\n'+a)
    if stage in ('cached','mutant'):
        a='\tif (distance > last || insns[last - distance].id != id)';s=one(s,a,'\tprobe_counts[2] += distance <= last;\n'+a)
        a='\t*mapping = ((uint32_t)insns[row].mapid << 16) | row;'
        s=one(s,a,'\t++probe_counts[3];\n'+(a if stage=='cached'else a.replace('| row;', '| (row ^ 1);')))
    return s+wrapper

def measure(root, work, source, build, archive, stage, cases, save):
    path=source/'arch/X86/X86Mapping.c';text=path.read_text()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    try:
        path.write_text(instrument(text,stage));rebuild()
        exe=work/'mapping-probe'
        sp.run(['clang','-O2','-I',source/'include',root/'probe.c',archive,'-lm','-o',exe],check=True)
        def get(*args):return list(map(int,sp.check_output([exe,*args],text=True).split()))
        domain=get('domain');assert domain[0]==327700
        records={}
        for key,(mode,data,index,bits)in cases.items():
            if mode in (1,2):records[key]=get(data,index,bits,str(mode))
        assert len(records)==18
        save('mapping-probes-'+stage,dict(domain=domain,records=records))
    finally:
        path.write_text(text);rebuild()
