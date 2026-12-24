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
    return s,c

link('base')
x86=src/'arch/X86'
s=(x86/'X86WordDecode.h').read_text()
c=(x86/'X86WordDecoder.c').read_text()
for name in ['control', 'block', 'pack', 'combo', 'split', 'share', 'reuse', 'packreuse', 'wide', 'quad', 'combowide']:
    h,source=transform(s,c,name)
    assert (s==h and source==c)==(name=='control')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',source,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
