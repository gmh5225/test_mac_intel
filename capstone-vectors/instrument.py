"""Count slow-scan attempts and successful VEX2 projections in an untimed image."""
def one(s,a,b):assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def instrument(source,stage,force=False):
    a='#include "X86Mapping.h"'
    exports='''
__attribute__((visibility("default"))) unsigned long long probe_counts[4];
__attribute__((visibility("default"))) unsigned long long count_vex2(bool hit)
{
	return probe_counts[hit ? 3 : 2];
}
'''
    if force and stage!='base':
        exports+='\n#define '+('X86_PUBLIC_VEX2_MISS32' if stage=='miss' else 'X86_PUBLIC_VEX2_FLAGS32')+'\n'
    s=one(source,a,a+'\n'+exports)
    a='cs_mode mode, MCInst *instr, uint16_t *size)\n{\n\tInternalInstruction insn = { 0 };'
    s=one(s,a,a+'\n\t++probe_counts[0];\n\tif (mode == CS_MODE_32 && code_len > 1 && (code[0] & 0xfe) == 0xc4 && (code[1] & 0xc0) == 0xc0)\n\t\t++probe_counts[1];')
    if stage!='base':
        a='const uint32_t word = X86_readPublicVex2Scan32(code, code_len);' if stage=='flags' else 'const uint32_t word = X86_readPublicVexScan32(code, code_len);'
        s=one(s,a,a+'\n\t\t++probe_counts[2];\n\t\tprobe_counts[3] += word != 0;')
        if stage=='mutant':s=one(s,'*instructionID = word >> 8;','*instructionID = (word >> 8) + (code[0] == 0xc4);')
    return s
