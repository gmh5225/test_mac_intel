"""Count full-string searches separately from fixed-width comparisons in a companion library."""
bridge=r'''
__attribute__((visibility("default"))) void probe_broadcast(cs_x86_op *op, const char *raw, size_t index)
{
    SStream s;
    memcpy(s.buffer,raw,sizeof(s.buffer));
    s.index=index;
    repair_avx_broadcast(op,&s);
}
int verify_mapping(csh h) { (void)h; return 0; }
'''
def instrument(code,stage):
    a=code.index('static void repair_avx_broadcast(');b=code.index('\nstatic void repair_vpcmp_id',a)
    body=code[a:b];needle='x86_avx_bcast broadcast = X86_AVX_BCAST_INVALID;';assert body.count(needle)==1
    if stage=='mutant':
        change='memory->avx_bcast = X86_AVX_BCAST_16;';assert body.count(change)==1
        body=body.replace(change,'memory->avx_bcast = X86_AVX_BCAST_2;')
    body=body.replace('strchr(','SEARCH_CHAR(').replace('strstr(','SEARCH_STRING(')
    pre='''unsigned long long probe_counts[4];
#define SEARCH_CHAR(s,c) (++probe_counts[3], strchr((s),(c)))
#define SEARCH_STRING(s,t) (++probe_counts[3], strstr((s),(t)))
'''
    body=body.replace(needle,needle+'''
	++probe_counts[0];
	probe_counts[1] += strchr(assembly->buffer, '{') != NULL;
	probe_counts[2] += strstr(assembly->buffer, "{1to") != NULL;''')
    return code[:a]+pre+body+'\n#undef SEARCH_STRING\n#undef SEARCH_CHAR\n'+bridge+code[b:]

