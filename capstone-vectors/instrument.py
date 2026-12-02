"""Count successful register writes on the normal i386 path, independent from the timed binary."""
def scalar_counters(s, mutant=False):
    plain='\tconst uint8_t modrm = code[1];\n\twriteUnsignedRegisterImmediate'
    assert s.count(plain)==1
    s=s.replace(plain,'\tconst uint8_t modrm = code[1];\n\textern unsigned long long probe_counts[4];\n\tif (code[0] == 0x80) ++probe_counts[3];\n\twriteUnsignedRegisterImmediate')
    mark='\t\t\tinsn->id = row->id;'
    assert s.count(mark)==1
    s=s.replace(mark,'\t\t\textern unsigned long long probe_counts[4];\n\t\t\t++probe_counts[3];\n'+mark)
    if mutant:
        old='modrm, reg->reg, 0);'
        assert s.count(old)==1
        s=s.replace(old,'modrm, reg->reg + (modrm == 0xd5 && opcode == 0xf7), 0);')
    return s
