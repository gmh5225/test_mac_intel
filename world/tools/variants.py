"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-base")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/base", "-t", "commands", "capstone_static"], text=True).splitlines()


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
    return build / name / "libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="base"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    sp.run(["clang++-18", build / "client.o", lib, "-o", out], check=True)
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        lib.unlink()


from pathlib import Path
def transform(s,c,n):
    if n=='control':return s,c
    # Build fixed-size transfers from the same fields of the generated detail header.
    # Keep the header aligned to the destination offsets, put both zero gaps into vectors.
    if 'head'in n:
        a=s.index('	word_put_common(detail, record);')
        s=s[:a]+'''	const char *in = (const char *)record;
	char heads[160] = {0};
	memcpy(heads,record->regs_read,8);
	memcpy(heads+40,in+24,10);
	memcpy(heads+136,in+40,8);
	memcpy(heads+153,in+48,2);
	memcpy(start,heads,160);
'''+s[s.index('\n',a):]
    if 'block'in n:
        a=s.index('	word_put_common(detail, record);')
        s=s[:a]+'''	const char *in = (const char *)record;
	uint64_t last;
	uint16_t count;
	memcpy(&last,in+40,8);
	memcpy(&count,in+48,2);
	memset(start,0,160);
	memcpy(start,record->regs_read,8);
	memcpy(start+40,in+24,10);
	memcpy(start+136,&last,8);
	memcpy(start+152,&(uint64_t){ (uint64_t)count<<8 },8);
'''+s[s.index('\n',a):]
    if 'combo'in n or 'split'in n:
        a=s.index('	word_put_common(detail, record);')
        s=s[:a]+'''	const char *in = (const char *)record;
	uint16_t count;
	memcpy(&count,in+48,2);
	memcpy(start,record->regs_read,8);
	memset(start+8,0,32);
	/* Zero the next block before installing the final register. */
	memset(start+48,0,88);
	memcpy(start+40,in+24,10);
	memcpy(start+136,in+40,8);
	memset(start+144,0,8);
	uint64_t last=(uint64_t)count<<8;
	memcpy(start+152,&last,8);
'''+s[s.index('\n',a):]
    if 'split'in n:
        s=s.replace('memset(start+48,0,88);','memset(start+48,0,96);').replace('memset(start+144,0,8);','memset(start+144,0,8);')
    if 'pack'in n:
        a=s.index('	word_put_common(detail, record);')
        s=s[:a]+'''	const char *in = (const char *)record;
	uint64_t low = 0,high = 0;
	memcpy(&low,in+32,2);
	memcpy(&high,in+48,2);
	high <<= 8;
	memcpy(start,record->regs_read,8);
	memset(start+8,0,32);
	memcpy(start+40,in+24,8);
	memcpy(start+48,&low,8);
	memset(start+56,0,80);
	memcpy(start+136,in+40,8);
	memset(start+144,0,8);
	memcpy(start+152,&high,8);
'''+s[s.index('\n',a):]
    if 'reuse'in n or 'share'in n:
        s=s.replace('uint64_t patches[2], slots[2];','uint64_t patches[2];').replace('	memcpy(slots, row->slot, 16);\n','').replace('	uint64_t slots[2];\n','')
        s=s.replace('uint64_t word, uint64_t number,\n					   uint32_t absolute,','const uint32_t *entries, uint64_t number,\n					   uint32_t absolute,')
        a=s.index('const x86_word_row *row, const uint8_t *code,',s.index('X86_FUNCTION(put_detail)'))
        s=s[:a]+'const uint32_t *indices, '+s[a:]
        a=s.index('		const uint32_t slot =',s.index('#define X86_PATCH'))
        b=s.index('		put(start + (patch >> 16)',a)
        s=s[:a]+s[b:]
        s=s.replace('(patch & 0xffff) + x86_index(slot, word)','(patch & 0xffff) + indices[i]')
        for k,col in enumerate(['(uint32_t)slots[0]','(uint32_t)(slots[0] >> 32)','(uint32_t)slots[1]','(uint32_t)(slots[1] >> 32)']):
            s=s.replace('x86_entry('+col+', word)',f'entries[{k}]')
        a=s.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h='''	uint32_t slots[4],indices[4],entries[4];
	memcpy(slots,row->slot,sizeof(slots));
	for (unsigned k=0;k<(compact?2:4);++k) {
		indices[k]=x86_index(slots[k],parts->word);
		entries[k]=(slots[k]&0xffff)+indices[k];
	}
'''
        s=s[:a]+h+s[a:]
        s=s.replace('(insn->detail, tables, row, code, parts, encoding, disp, number,','(insn->detail, tables, indices, row, code, parts, encoding, disp, number,').replace('(insn, tables, row, parts->word, number,','(insn, tables, row, entries, number,')
        if 'reuse' in n:
            s=s.replace('uint64_t patches[2];','uint32_t patches[4];').replace('(uint32_t)(patches[i / 2] >> 32 * (i % 2))','patches[i]')
        c=c.replace('WORD_INLINE uint32_t x86_entry', 'WORD_INLINE __attribute__((unused)) uint32_t x86_entry')
    if 'quad' in n:
        a=s.index('	word_put_common(detail, record);')
        s=s[:a]+'''	const char *in=(const char *)record;
	uint64_t small=0, high=0;
	memcpy(&small,in+32,2);
	memcpy(&high,in+48,2);
	high <<= 8;
	uint64_t q[20]={0};
	memcpy(q,in+16,8);
	memcpy(q+5,in+24,8);
	q[6]=small;
	memcpy(q+17,in+40,8);
	q[19]=high;
	memcpy(start,q,sizeof(q));
'''+s[s.index('\n',a):]
    if 'quad' in n or 'wide' in n:
        # Compile the wide reader for the feature-checked target. Keep the regular fallback.
        a=s.index('#pragma clang attribute pop')
        s=s[:a]+s[a:].replace('#pragma clang attribute pop','''#pragma clang attribute pop
#pragma clang attribute push(__attribute__((target("avx512f,avx512bw,avx512vl,bmi2"),min_vector_width(512))), apply_to = function)
X86_DEFINE_DECODERS(Quad, X86_DETAIL)
#pragma clang attribute pop''',1)
        a=s.index('if (handle->detail_opt && __builtin_cpu_supports("avx2")')
        s=s[:a]+'''if (handle->detail_opt && __builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512bw") &&
               __builtin_cpu_supports("avx512vl") && __builtin_cpu_supports("bmi2") && __builtin_cpu_supports("avx2"))
                return X86_FUNCTION(nextQuad);
        '''+s[a:]
    if 'early' in n:
        a=s.index('			const x86_word_row *row = X86_FUNCTION( \\')
        s=s[:a]+'''			if (X86_WIDE && output == X86_DETAIL && WORD_UNLIKELY(at[0] == 0x62)) \\
				return X86_disasmIterTextOrdinary(ud, code, size, address, insn); \\
'''+s[a:]
    if 'lane' in n or 'bank' in n:
        import ast,struct
        srcdir=Path('capstone-base/arch/X86') if Path('capstone-base/arch/X86').exists() else Path('capstone/arch/X86')
        for bits in (32,64):
            inc='X86GenWordTemplates%d.inc'%bits
            data=(srcdir/inc).read_text()
            tables=''
            if 'lane' in n:
                raw=ast.literal_eval('['+data.split('/* word_values */')[1].split('{')[1].split('}')[0]+']')
                tables+='static const uint64_t x%d_lanes[]={\n'%bits+','.join(str((v&65535)|((v >>16)<<32))+'ULL' for v in raw)+'\n};\n'
            if 'bank' in n:
                def items(key):
                    return [ast.literal_eval(line.strip().rstrip(',').replace('{','[').replace('}',']')) for line in data.split('/* '+key+' */')[1].split('\n\t},')[0].strip().splitlines()[1:]]
                heads=[]
                indices=[]
                for r in items('word_details'):
                    x=bytearray(160)
                    struct.pack_into('<4H',x,0,*r[1])
                    struct.pack_into('<BB4H',x,40,r[2],r[3],*r[4])
                    struct.pack_into('<8B',x,136,r[8],*r[9])
                    struct.pack_into('<BB',x,153,r[10],r[11])
                    if x not in heads:heads.append(x)
                    indices.append(heads.index(x))
                tables+='static const uint64_t x%d_bank[][20]={\n'%bits+',\n'.join('{'+','.join(str(v)+'ULL' for v in struct.unpack('<20Q',x))+'}' for x in heads)+'\n};\n'
                a,b=data.split('/* word_rows */')
                b,d=b.split('\n\t},',1)
                lines=b.splitlines()
                for i,r in enumerate(items('word_rows'),2):
                    if r[4]&(3<<19): continue
                    assert r[8]==0 and lines[i].endswith(',0},')
                    lines[i]=lines[i][:-3]+str(indices[r[6]])+'},'
                data=a+'/* word_rows */'+'\n'.join(lines)+'\n\t},'+d
            c=c.replace('#include "'+inc+'"',tables+ (data if 'bank' in n else '#include "'+inc+'"'))
    if 'bank' in n:
        s=s.replace('	word_put_common(detail, record);','''	if(!special)
		word_copy(start,(const char *)X86_FUNCTION(bank)[row->more],160);
	else
		word_put_common(detail, record);''')
    if 'lane' in n:
        a=s.index('#define X86_PATCH')
        b=s.index('#undef X86_PATCH',a)
        m=s[a:b].replace('X86_PATCH(i, put)','X86_PATCH(i, put, pool)').replace('values + (patch','pool + (patch').replace('x86_put_pair);','x86_lane, X86_FUNCTION(lanes));').replace('x86_put_signed);','x86_put_signed, values);')
        s=s[:a]+m+s[b:]
        c=c.replace('/* Two halves of a value', 'WORD_INLINE void x86_lane(char *to,const uint64_t *v){memcpy(to,v,8);}\n/* Two halves of a value')
    if 'shorter' in n:
        a=s.index('	const uint32_t wide = X86_WIDE',s.index('X86_FUNCTION(put_detail)'))
        b=s.index('	uint64_t patches',a)
        h=s[a:b]
        h=h.replace('if (!compact && parts->has_sib)', 'if (parts->has_sib)')
        s=s[:a]+'''	if (compact) {
		const uint32_t wide = X86_WIDE && !(word >> X86_WORD_ADSIZE & 1);
		const uint32_t prefix = (encoding->prefix & 0xffffff00u) |
				(row->control & X86_CONTROL_REPEAT ? encoding->prefix & 0xff : 0);
		uint64_t initial[5]={prefix| (uint64_t)encoding->opcode<<32,
			encoding->rex | (4u + 4 * wide) << 8 | parts->modrm << 16 | parts->sib << 24,0,0,0};
		memcpy(x86,initial,offsetof(cs_x86,sib_base)+sizeof(x86_reg));
		const uint64_t offsets = modrm_at | immediate_at << 24 | (uint64_t)immediate_size << 32;
		memcpy(x86+offsetof(cs_x86,encoding),&offsets,8);
	} else {
'''+h+'	}\n'+s[b:]
    if 'zeros' in n:
        # Maintain the exact fixed zero suffix. Merge writes to adjacent bytes.
        s=s.replace('memset(to + fragment, 0, sizeof(insn->op_str) - fragment);','memset(to, 0, sizeof(insn->op_str));')
    if 'flat' in n:
        # Construct patches with 32-bit extracts, instead of splitting 64-bit lanes.
        s=s.replace('uint64_t patches[2], slots[2];','uint32_t patches[4], slots[4];')
        a=s.index('#define X86_PATCH')
        s=s[:a]+s[a:].replace('(uint32_t)(patches[i / 2] >> 32 * (i % 2))','patches[i]').replace('(uint32_t)(slots[i / 2] >> 32 * (i % 2))','slots[i]')
    return s,c

link('base')
x86=src/'arch/X86'
s=(x86/'X86WordDecode.h').read_text()
c=(x86/'X86WordDecoder.c').read_text()
for name in ['control', 'block', 'lane', 'bank', 'banklane', 'flat', 'blocklane', 'blockflat', 'early', 'blockearly', 'blocklaneflat']:
    h,source=transform(s,c,name)
    assert (s==h and source==c)==(name=='control')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',source,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
