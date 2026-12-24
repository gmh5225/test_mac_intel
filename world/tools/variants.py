"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-word")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/word", "-t", "commands", "capstone_static"], text=True).splitlines()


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
    return build / name / "capstone/libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="word"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    root = build / "word"
    line = sp.check_output(["ninja", "-C", root, "-t", "commands", "world"], text=True).splitlines()[-1]
    command = shlex.split(line)
    command = command[command.index("&&") + 1:]
    command = command[:command.index("&&")]
    assert "capstone/libcapstone.a" in command
    command[command.index("capstone/libcapstone.a")] = str(lib.resolve())
    command[command.index("-o") + 1] = str(out.resolve())
    sp.run(command, cwd=root, check=True)
    if name in ("word", "old"):
        assert out.read_bytes() == (build / name / "world").read_bytes()
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        lib.unlink()

link("word")
arch = "arch/X86/X86WordDecoder.c"
def guards(h,c,n):
    if any(z in n for z in ['pairchk','maskchk','soft','cmp','guard','optchk','small','equal','ccmp','honest','fuse','thru']):
        expect='''typedef struct x86_native_output {
	Disasm_t decoder;
	GetID_t id;
	Printer_t printer;
	PostPrinter_t post;
	cs_vsnprintf_t format;
} x86_native_output;
static const x86_native_output word_defaults={X86_getInstruction, X86_get_insn_id, X86_Intel_printInst, X86_postprinter, cs_default_vsnprintf};
'''
        use=any(z in n for z in ('pairchk','maskchk','equal','soft','small','fuse','thru'))
        f='WORD_INLINE bool test_output(const cs_struct *h) {\n'
        if use:f+='	const x86_native_output *p=(const x86_native_output*)word_opaque(&word_defaults);\n'
        options=['h->no_text','h->imm_unsigned!=0','h->mnem_list!=NULL','h->doing_mem','h->syntax!=CS_OPT_SYNTAX_INTEL && h->syntax!=CS_OPT_SYNTAX_DEFAULT']
        actual=['h->disasm','h->insn_id','h->printer','h->post_printer','cs_vsnprintf']
        wanted=['p->decoder','p->id','p->printer','p->post','p->format'] if use else ['X86_getInstruction','X86_get_insn_id','X86_Intel_printInst','X86_postprinter','cs_default_vsnprintf']
        def join(q,sep):return '('+(' '+sep+' ').join('('+t+')' for t in q)+')'
        cb=[a+'!='+b for a,b in zip(actual,wanted)]
        if 'small'in n or 'honest'in n:options=options[1:4]
        if 'soft'in n or 'optchk'in n:
            expr=join(options,'|')+' || '+join(cb,'||')
        elif 'ccmp' in n or 'maskchk' in n:
            expr=join(options,'|')+' || '+join(cb,'|')
        elif 'fuse' in n or 'guard' in n:
            expr=join(options+cb,'|')
        elif 'thru'in n:
            expr=join(cb+options,'||')
        elif 'equal'in n:
            expr=join(options,'||')+' || '+join(cb,'|')
        else:expr=join(options+cb,'||')
        f+='	return '+expr+';\n}\n'
        c=c.replace('/* How many bytes', (expect if use else '')+f+'/* How many bytes')
        h=h.replace('X86_OUTPUT_UNSUPPORTED(handle, false)','test_output(handle)')
        if use:
            h=h.replace('		if (WORD_UNLIKELY( \\', '		const x86_native_output *p=(const x86_native_output*)word_opaque(&word_defaults); '+chr(92)+'\n		if (WORD_UNLIKELY( '+chr(92))
            h=h.replace('handle->disasm != X86_getInstruction','handle->disasm != p->decoder').replace('X86_get_insn_id :','p->id :')
    if 'splitter' in n:
        h=h.replace('if (split_map) {','if (split_map || X86_WIDE) {')
    if 'pick' in n:
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex=(first&240)==64;
		const uint32_t *plans=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		const uint64_t body=WORD_CHOICE(rex)?bytes>>8:bytes;
		const unsigned prefix=WORD_CHOICE(rex)? ((first&15)+1)*512 : 0;
		const bool escaped=(body&255)==15;
		const uint32_t root=WORD_CHOICE(escaped)? 256+(body>>8&255):body&255;
		const uint32_t plan=plans[prefix+root];
		const uint32_t modrm=body>>(escaped?16:8);
		const uint32_t a=lengths[first>>8&2047],b=lengths[first>>16&2047];
		const uint32_t len=WORD_CHOICE(rex)? b:a;
		length=rex+((plan>>3)&15)+(plan&(WORD_CHOICE(escaped)?lengths[modrm&2047]:len));
'''+h[b:]
    if 'save' in n:
        a=h.index('			x86_write_header(insn, id, where, length, at, masked);')
        b=h.index('			*code = at + length;',a)
        e=h.index('			return true;',b)
        f=h.index('			insn->mnemonic[0]',a)
        h=h[:a]+h[a:f]+h[b:b+len('			*code = at + length;')+3]+h[f:b]+h[b+len('			*code = at + length;')+3:]
    if 'planid' in n:
        h=h.replace('id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];','id = (plan&0xff00) ? ids[(plan>>16)+(modrm&255)]: plan>>16;')
    if 'shortcut' in n:
        # Reuse decoded address byte fields; off the cursor dependency no need to read low bits of SIB to pick a group.
        h=h.replace('const uint32_t bits = x86_scan64.vex_shape[opcode];','if (WORD_LIKELY(opcode != 0x77))return 3+three+tail+(x86_scan64.vex_shape[opcode]&1);\n	const uint32_t bits = x86_scan64.vex_shape[opcode];')
    return h,c
def nextprobe(h,c,n):
    if 'pred' in n or 'vec' in n:
        assert 'X86_MASKED' in c
        mode='svc' if 'vec' in n else 'sve'
        v='''	svbool_t p=svwhilelt_b8_u32(0,size);
	svst1_u8(p,to,svld1_u8(p,src));'''
        if mode=='svc':
            v='''	svbool_t p=svwhilelt_b8_u32(0,size);
	svst1_u8(p,to,svld1_u8(svwhilelt_b8_u32(0,16),src));'''
        c=c.replace('/* Write the members of an instruction', '''#include <arm_sve.h>
#include <sys/auxv.h>
#include <asm/hwcap.h>
static inline __attribute__((target("sve"))) void use_bytes(uint8_t *to,const uint8_t *src,unsigned size) {
'''+v+'''
}
/* Write the members of an instruction''')
        c=c.replace('	(void)masked;', '''	if (masked) {
		use_bytes(insn->bytes,code,size);
		return;
	}''')
        h=h.replace('#undef X86_DEFINE_NEXT','''__attribute__((target("sve")))
X86_DEFINE_NEXT(Pred, X86_ID, ID, true, false)
__attribute__((target("sve")))
X86_DEFINE_NEXT(PredFull, X86_DETAIL, Detail, true, false)
#undef X86_DEFINE_NEXT''')
        h=h.replace('		return X86_FUNCTION(nextID);','''		if (getauxval(AT_HWCAP)&HWCAP_SVE) return X86_FUNCTION(nextPred);
		return X86_FUNCTION(nextID);''')
        h=h.replace('	return handle->detail_opt ? X86_FUNCTION(nextDetail) :','''	if (handle->detail_opt && (getauxval(AT_HWCAP)&HWCAP_SVE)) return X86_FUNCTION(nextPredFull);
	return handle->detail_opt ? X86_FUNCTION(nextDetail) :''')
        a=h.index('#define X86_DEFINE_NEXT')
        h=h[:a]+h[a:].replace('x86_put_header(insn, row->id, where,','x86_write_header(insn, row->id, where,').replace('parts.length, at);','parts.length, at, masked);')
    if 'look' in n:
        # short primary addresses without an escape branch, only add an escape byte to the selected address
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex=(first&240)==64;
		const uint32_t *plans=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		const unsigned prefix=WORD_CHOICE(rex)? ((first&15)+1)*512 : 0;
		const uint32_t a=first&255,b=(first>>8)&255;
		const uint32_t op=WORD_CHOICE(rex)? b : a;
		const uint64_t after=WORD_CHOICE(rex)?bytes>>16:bytes>>8;
		const uint32_t sub=WORD_CHOICE(op==15)?256+(after&255):op;
		const uint32_t plan=plans[prefix+sub];
		const uint32_t modrm=WORD_CHOICE(op==15)?(after>>8):after;
		const uint32_t pa=plans[a], pb=plans[b];
		const uint32_t la=lengths[first>>8&2047],lb=lengths[first>>16&2047];
		const uint32_t one=WORD_CHOICE(rex)? (1+((pb>>3)&15)+(pb&lb)+(((first&0xf8f8)==0xb848)?4:0)) : ((pa>>3)&15)+(pa&la);
		length=WORD_CHOICE(op==15)? rex+((plan>>3)&15)+(plan&lengths[modrm&2047]):one;
'''+h[b:]
    if 'part' in n:
        # Derive byte positions independently from 0f and REX fields
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex=(first&240)==64;
		const uint32_t *plans=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		const unsigned prefix=WORD_CHOICE(rex)? ((first&15)+1)*512 : 0;
		const uint32_t a=first&255,b=(first>>8)&255;
		const uint32_t op=WORD_CHOICE(rex)? b : a;
		const uint64_t after=WORD_CHOICE(rex)?bytes>>16:bytes>>8;
		const uint32_t sub=WORD_CHOICE(op==15)?256+(after&255):op;
		const uint32_t plan=plans[prefix+sub];
		const uint32_t modrm=WORD_CHOICE(op==15)?(after>>8):after;
		length=rex+((plan>>3)&15)+(plan&lengths[modrm&2047]);
'''+h[b:]
    if 'merge' in n:
        h=h.replace('	const uint32_t fields = (uint32_t)(bytes >> (escaped ? 16 : 8));','	const uint32_t fields = WORD_CHOICE(escaped)? (uint32_t)(bytes>>16) : (uint32_t)(bytes>>8);')
        a=h.index('	bytes >>= 8 * escaped;')
        b=h.index('	encoding->rex = extended ?',a)
        h=h[:a]+h[a:b].replace('	bytes >>= 8 * escaped;','').replace('(uint32_t)(bytes >> 8) & 0xff','fields & 0xff').replace('(uint32_t)(bytes >> 16) & 0xff','(fields >> 8) & 0xff').split('	encoding->opcode =')[0]+'''	encoding->opcode = (uint32_t)bytes & (escaped ? 65535u : 255u);
'''+h[b:]
    if 'single' in n:
        h=h.replace('	if (WORD_UNLIKELY(!entry))\n		return NULL;\n','')
    if 'planbit' in n:
        # Select the short writer without inspecting row->control.
        a=h.index('	const uint16_t choice = rows[')
        b=h.index('	*choice_out = choice;',a)
        # Spare bit of primary entry stores immediate classification; synthetic choice needs a separate channel.
        h=h.replace('	uint32_t *choice_out','	uint32_t *choice_out')
        h=h.replace('if (!(row->control & \\\n					      X86_CONTROL_IMMEDIATE))','if (!parts.immediate_size)')
    if 'mapkey' in n:
        # First two table lookups use the same encoded ModR/M address
        a=h.index('	const uint64_t behind = bytes >> 8;')
        b=h.index('	const uint8_t key = x86_row_key',a)
        h=h[:a]+'''	const uint32_t op=WORD_CHOICE(extended)? (first>>8)&255 : first&255;
	const uint32_t base=WORD_CHOICE(extended)? ((first&15)+1)*512 : 0;
	const uint64_t tail=WORD_CHOICE(extended)?bytes>>16:bytes>>8;
	const bool escaped=op==15;
	const uint32_t root=WORD_CHOICE(escaped)? 256+(tail&255):op;
	const uint32_t entry=plans[base+root];
	if(WORD_UNLIKELY(!entry))return NULL;
	const uint32_t fields=WORD_CHOICE(escaped)? tail>>8 : tail;
'''+h[b:]
        a=h.index('	bytes >>= 8 * escaped;')
        b=h.index('	encoding->rex = extended ?',a)
        h=h[:a]+h[a:b].replace('	bytes >>= 8 * escaped;','').replace('(uint32_t)(bytes >> 8) & 0xff','fields & 0xff').replace('(uint32_t)(bytes >> 16) & 0xff','(fields >> 8) & 0xff').split('	encoding->opcode =')[0]+'''	encoding->opcode = op | (WORD_CHOICE(escaped) ? ((tail&255)<<8) : 0);
'''+h[b:]
    if 'skipmap' in n:
        h=h.replace('	const uint32_t root = WORD_CHOICE(escaped) ? 256 + (bytes >> 8 & 255) :','	const uint32_t root = WORD_UNLIKELY(escaped) ? 256 + (bytes >> 8 & 255) :')
        a=h.index('	const uint32_t root = WORD_UNLIKELY(escaped)')
        b=h.index('	const uint8_t key = x86_row_key',a)
        h=h[:a]+'''	const uint32_t base = extended ? ((first & 15) + 1) * 512 : 0;
	uint32_t fields,root;
	if (WORD_UNLIKELY(escaped)){
		fields=(uint32_t)(bytes>>16);root=256+(bytes>>8&255);
	} else {
		fields=(uint32_t)(bytes>>8);root=bytes&255;
	}
	const uint32_t entry=plans[base+root];
	if(WORD_UNLIKELY(!entry))return NULL;
'''+h[b:]
        a=h.index('	bytes >>= 8 * escaped;')
        b=h.index('	encoding->rex = extended ?',a)
        h=h[:a]+h[a:b].replace('	bytes >>= 8 * escaped;','').replace('(uint32_t)(bytes >> 8) & 0xff','fields & 0xff').replace('(uint32_t)(bytes >> 16) & 0xff','(fields >> 8) & 0xff').split('	encoding->opcode =')[0]+'''	encoding->opcode = (uint32_t)bytes & (escaped ? 65535u : 255u);
'''+h[b:]
    if 'flash' in n:
        a=h.index('	const uint32_t entry = plans[base + root];')
        b=h.index('	uint64_t address = x86_address',a)
        e=h.index('	const uint32_t at =',b)
        h=h[:a]+h[a:b].split('	const uint8_t key')[0]+h[b:e]+'	const uint8_t key'+h[a:b].split('	const uint8_t key')[1]+h[e:]
    if 'byte' in n:
        # Clear the SIB and displacement only once on compact records and issue two whole vectors.
        a=h.index('	memcpy(x86 + offsetof(cs_x86, disp)')
        b=h.index('	const uint64_t offsets',a)
        h=h[:a]+'''	if(compact)memset(x86+16,0,20);else {
'''+h[a:b]+'''	}
'''+h[b:]
    if 'glide' in n:
        a=h.index('		const uint64_t where = *address;',h.index('		*address = where + length;'))
        b=h.index('		if (WORD_LIKELY(left >= X86_READ_AHEAD))',a)
        h=h[:a]+h[b:]
        a=h.index('					x86_put_header(insn, row->id, where,') if 'x86_put_header(insn, row->id, where,' in h else h.index('					x86_write_header(insn, row->id, where,')
        h=h[:a]+'					const uint64_t where = *address; '+chr(92)+'\n'+h[a:]
        a=h.index('				/* From here the writer')
        a=h.rindex('\n				x86_',0,a)
        h=h[:a]+'\n				const uint64_t where = *address; '+chr(92)+h[a:]
    return h,c
def new(h,c,n):
    import ast
    if 'edge' in n:
        # The plan can only vary with prefix.W on mov-imm widths.
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex = (first & 0xf0) == 0x40;
		const unsigned base = ((first & 15)+1)*512;
		const uint32_t *p=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		uint32_t modrm,plan;
		if (rex) {
			if (WORD_UNLIKELY((first & 0xff00) == 0x0f00)) {
				plan=p[base+256+(first>>16&255)];
				modrm=bytes>>24;
			} else {
				plan=p[base+(first>>8&255)];
				modrm=first>>16;
			}
		} else if (WORD_UNLIKELY((first&255)==15)) {
			plan=p[256+(first>>8&255)];
			modrm=first>>16;
		} else {
			plan=p[first&255];
			modrm=first>>8;
		}
		length=rex+((plan>>3)&15)+(plan&lengths[modrm&2047]);
'''+h[b:]
    if 'dual' in n:
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex = (first & 0xf0) == 0x40;
		const unsigned base = ((first & 15)+1)*512;
		const uint32_t *p=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		uint32_t modrm,plan;
		const uint32_t a=first&255,b=(first>>8)&255;
		const uint32_t root=WORD_CHOICE(rex)?base+b:a;
		const uint32_t fields=WORD_CHOICE(rex)?first>>16:first>>8;
		const uint32_t selected=WORD_CHOICE(rex)?b:a;
		if (WORD_UNLIKELY(selected==15)) {
			plan=p[(rex?base:0)+256+(fields&255)];
			modrm=bytes>>(rex?24:16);
			length=rex+((plan>>3)&15)+(plan&lengths[modrm&2047]);
		} else {
			plan=p[root];
			modrm=fields;
			const uint32_t l1=lengths[first>>8&2047],l2=lengths[first>>16&2047];
			length=rex+((plan>>3)&15)+(plan&(WORD_CHOICE(rex)?l2:l1));
		}
'''+h[b:]
    if 'half' in n:
        h=h.replace('		id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];','		id = (plan&0xff00) ? ids[(plan >> 16) + (modrm & 255)] : plan>>16;')
    if 'fast' in n:
        h=h.replace('if (split_map) {','if (X86_WIDE || split_map) {')
    if 'vex' in n:
        # Project (map,W,L,pp,memory,opcode) into two halfword plans read together.
        data=(src/'arch/X86/X86GenWordScan.inc').read_text().split('} x86_scan64 =')[1]
        vals=ast.literal_eval('['+data.split('/* vex */')[1].split('{')[1].split('}')[0]+']')
        q=[vals[i] | (vals[i+16]<<16) for i in range(len(vals)) if not i&16]
        tab='static const uint32_t grouped_vex[12288]={\n'+',\n'.join(','.join(str(z)+'u' for z in q[i:i+16]) for i in range(0,len(q),16))+'\n};\n'
        c=c.replace('#include "X86GenWordScan.inc"',tab+'#include "X86GenWordScan.inc"')
        h=h.replace('const uint32_t plan =\n		x86_scan64.vex[header | opcode << 5 | memory << 4];','''const uint32_t both=grouped_vex[header | opcode<<4];
	const uint32_t plan=WORD_CHOICE(memory)? both>>16 : both&65535;''').replace('((map - 1) << 13)','((map - 1) << 12)').replace('const uint32_t map = header >> 13;', 'const uint32_t map = header >> 12;')
    if 'add' in n:
        h=h.replace('const uint32_t bits = x86_scan64.vex_shape[opcode];','''if (WORD_LIKELY(opcode!=0x77)) return 3+three+tail+(x86_scan64.vex_shape[opcode]&1);
	const uint32_t bits = x86_scan64.vex_shape[opcode];''')
    if 'slim' in n:
        # Avoid carrying the prior insn->bytes read into the store. Split into two writes only when length > 8.
        k=c.index('	const uint8x16_t positions')
        c=c[:k]+'''	if (size<=8) {
		uint64_t low,prev;
		memcpy(&low,code,8);memcpy(&prev,insn->bytes,8);
		const uint64_t mask=UINT64_MAX >> ((8-size)*8);
		const uint64_t v=(low & mask)|(prev & ~mask);
		memcpy(insn->bytes,&v,8);
		return;
	}
'''+c[k:]
    if 'long' in n:
        k=c.index('	const uint8x16_t positions')
        c=c[:k]+'''	if (size<=8) {
		copy_insn_bytes(insn, code, true);
		return;
	}
'''+c[k:]
    if 'two' in n:
        # Select both text and detail from the same two fields, skip unused copies and zero exactly.
        i=h.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h=h[:i]+'''	if (writer==X86_PLAIN && (row->slot[1].mask==31) && WORD_LIKELY(insn->detail)) {
		const uint64_t word=parts->word;
		const uint32_t a=x86_index(*(const uint32_t *)(row->slot),word),b=(word>>row->slot[1].shift)&31;
		const cs_word_detail *record=tables->word_details+row->detail;
		const cs_word_text *p=tables->word_texts+row->slot[0].base+a;
		const x86_word_wide *q=tables->word_wides+row->slot[1].base+b;
		const uint32_t *v0=tables->word_values+record->value[0].base+a;
		const uint32_t *v1=tables->word_values+record->value[1].base+b;
		cs_detail *d=insn->detail;
		X86_FUNCTION(put_detail)(d,tables,row,code,parts,encoding,disp,number,next,X86_NOPATCH);
		x86_put_pair((char *)&d->x86.operands[0].reg,v0);
		x86_put_pair((char *)&d->x86.operands[1].reg,v1);
		memcpy(insn->mnemonic,row->mnemonic,16);memset(insn->mnemonic+16,0,16);
		char *to=insn->op_str;
		x86_clear_text_tail(insn);
		memcpy(to,p,16);to+=p->length;
		memcpy(to,q,16);memset(to+16,0,16);
		return;
	}
'''+h[i:]
        h=h.replace('*(const uint32_t *)(row->slot)','((uint32_t)row->slot[0].mask<<24)|((uint32_t)row->slot[0].shift<<16)')
        h=h.replace('if (writer != X86_NO_SLOTS) {\n		X86_PATCH','if (writer != X86_NO_SLOTS && writer != X86_NOPATCH) {\n		X86_PATCH').replace('if (writer != X86_PLAIN && writer != X86_MEMORY_PAIR)','if (writer != X86_PLAIN && writer != X86_MEMORY_PAIR && writer != X86_NOPATCH)')
        c=c.replace('	X86_PLAIN,','	X86_PLAIN,\n	X86_NOPATCH,').replace('writer == X86_PLAIN;', 'writer == X86_PLAIN || writer == X86_NOPATCH;')
    if 'many' in n:
        # A static table address is sufficient. Let LLVM fold the pair of stores to each 16-byte tail.
        a=h.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h=h[:a]+'''	x86_word_row local;
	if (output==X86_DETAIL && writer!=X86_GENERAL) {
		local=*row;
		row=&local;
	}
'''+h[a:]
    if 'zero' in n:
        h=h.replace('	const uint32_t *values =','	const uint32_t *values =')
        h=h.replace('	word_put_common(detail, record, X86_BLOCK_OUTPUT);','''	if (!special && (!(record->regs_read_count|record->regs_write_count|record->groups_count|record->writeback)))
		memset(start,0,offsetof(cs_detail,x86));
	else
		word_put_common(detail, record, X86_BLOCK_OUTPUT);''')
    if 'light' in n:
        h=h.replace('	word_put_common(detail, record, X86_BLOCK_OUTPUT);','''	if (!special && (!(record->regs_read_count|record->groups_count|record->writeback)) && record->regs_write_count<=1) {
		memset(start,0,offsetof(cs_detail,x86));
		detail->regs_write[0]=record->regs_write[0];
		detail->regs_write_count=record->regs_write_count;
	} else word_put_common(detail, record, X86_BLOCK_OUTPUT);''')
    if any(v in n for v in ('prefab','packed','spread','duo')):
        import struct
        data=(src/'arch/X86/X86GenWordTemplates64.inc').read_text()
        rows=[ast.literal_eval(line.strip().rstrip(',').replace('{','[').replace('}',']')) for line in data.split('/* word_details */')[1].split('\n\t},')[0].strip().splitlines()[1:]]
        head=[]
        for r in rows:
            x=bytearray(160)
            struct.pack_into('<4H',x,0,*r[1])
            struct.pack_into('<BB4H',x,40,r[2],r[3],*r[4])
            struct.pack_into('<8B',x,136,r[8],*r[9])
            struct.pack_into('<BB',x,153,r[10],r[11])
            head.append(x)
        key='	word_put_common(detail, record, X86_BLOCK_OUTPUT);'
        if 'prefab' in n:
            tab='static const uint8_t common_head[][160]={\n'+',\n'.join('{'+','.join(map(str,entry))+'}' for entry in head)+'\n};\n'
            c=c.replace('#include "X86GenWordScan.inc"',tab+'#include "X86GenWordScan.inc"')
            h=h.replace(key,'	word_copy(start, (const char *)common_head[row->detail], 160);')
        if 'packed'in n:
            tab='static const uint8_t common_head[][64]={\n'+',\n'.join('{'+','.join(map(str,x[:8]+x[40:48]+x[48:56]+x[136:144]+x[144:160]))+'}' for x in head)+'\n};\n'
            c=c.replace('#include "X86GenWordScan.inc"',tab+'#include "X86GenWordScan.inc"')
            h=h.replace(key,'''	const uint8_t *hh = common_head[row->detail];
	const uint8x16_t empty=vdupq_n_u8(0), firsth=vld1q_u8(hh),secondh=vld1q_u8(hh+16),thirdh=vld1q_u8(hh+32);
	uint8_t *u=(uint8_t *)start;
	vst1q_u8(u,vcombine_u8(vget_low_u8(firsth),vdup_n_u8(0)));
	vst1q_u8(u+16,empty);
	vst1q_u8(u+32,vcombine_u8(vdup_n_u8(0),vget_high_u8(firsth)));
	vst1q_u8(u+48,vcombine_u8(vget_low_u8(secondh),vdup_n_u8(0)));
	vst1q_u8(u+64,empty);vst1q_u8(u+80,empty);vst1q_u8(u+96,empty);vst1q_u8(u+112,empty);
	vst1q_u8(u+128,vcombine_u8(vdup_n_u8(0),vget_high_u8(secondh)));vst1q_u8(u+144,thirdh);''')
        if 'spread'in n or 'duo' in n:
            vs=ast.literal_eval('['+data.split('/* word_values */')[1].split('{')[1].split('}')[0]+']')
            tab='static const uint64_t wide_vals[]={'+','.join(str((x&65535)|((x&0xffff0000)<<16))+'ULL' for x in vs)+'};\n'
            c=c.replace('#include "X86GenWordScan.inc"',tab+'''WORD_INLINE void load_wide(char *to,const uint64_t *v) {memcpy(to,v,8);}
#include "X86GenWordScan.inc"''')
            h=h.replace('X86_PATCH(i, put)','X86_PATCH(i, put, pool)').replace('values + (patch & 0xffff)', 'pool + (patch & 0xffff)').replace(', x86_put_pair);',', load_wide, wide_vals);').replace(', x86_put_signed);',', x86_put_signed, values);')
    if 'duo' in n:
        h=h.replace('		uint32_t slots[3];','		uint32_t slots[3];')
    if 'shorter' in n:
        # Load first and second from the primary 512-entry roots; adjust only rex.W mov widths.
        i=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        j=h.index('		id = ids[',i)
        h=h[:i]+'''		const bool rex=(first&240)==64;
		const uint32_t *plans=x86_scan64.primary;
		const uint16_t *ids=x86_scan64.ids;
		const unsigned prefix=WORD_CHOICE(rex)? ((first&15)+1)*512 : 0;
		const uint32_t a=first&255,b=(first>>8)&255;
		const uint32_t op=WORD_CHOICE(rex)? b : a;
		uint32_t modrm,plan;
		if (WORD_UNLIKELY(op==15)) {
			plan=plans[prefix+256+((bytes>>(rex?16:8))&255)];
			modrm=bytes>>(rex?24:16);
			length=rex+((plan>>3)&15)+(plan&lengths[modrm&2047]);
		} else {
			const uint32_t pa=plans[a], pb=plans[b];
			const uint32_t la=lengths[first>>8&2047],lb=lengths[first>>16&2047];
			plan=plans[prefix+op];
			modrm=WORD_CHOICE(rex)?first>>16:first>>8;
			length=WORD_CHOICE(rex)? (1+((pb>>3)&15)+(pb&lb)+(((first&0xf8f8)==0xb848)?4:0)) : ((pa>>3)&15)+(pa&la);
		}
'''+h[j:]
    if 'fresh' in n:
        h=h.replace('if (split_map) {','if (X86_WIDE || split_map) {')
        h=h.replace('bytes = WORD_CHOICE(rex) ? bytes >> 8 : bytes;', 'bytes = rex ? bytes >> 8 : bytes;').replace('WORD_CHOICE(rex) ? ((first & 15) + 1) * 512 : 0;', 'rex ? ((first & 15)+1)*512 : 0;')
    if 'publish' in n:
        # Publish code after writing bytes, before zeroing other output fields. Preserve write ordering.
        a=h.index('			insn->mnemonic[0] = insn->op_str[0] = 0;',h.index('x86_write_header(insn, id, where'))
        b=h.index('			*code = at + length;',a)
        e=h.index('			return true;',b)
        h=h[:a]+h[b:e]+h[a:b]+h[e:]
    return h,c
def edit(h,c,n):
    if 'reuse' in n:
        # Freeze the slots across output stores, including the stores to cs_insn.
        s='const uint64_t fields[2], '
        a=h.index('const x86_word_row *row,',h.index('X86_FUNCTION(put_strings)'))
        h=h[:a]+s+h[a:]
        a=h.index('const x86_word_row *row,',h.index('X86_FUNCTION(put_detail)'))
        h=h[:a]+s+h[a:]
        h=h.replace('memcpy(slots, row->slot, 16);','memcpy(slots, fields, 16);').replace('memcpy(slots, row->slot, sizeof(slots));','memcpy(slots, fields, sizeof(slots));')
        a=h.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h=h[:a]+'''	uint64_t fields[2];
	memcpy(fields, row->slot, sizeof(fields));
'''+h[a:]
        h=h.replace('(insn->detail, tables, row, code, parts, encoding, disp, number,','(insn->detail, tables, fields, row, code, parts, encoding, disp, number,').replace('(insn, tables, row, parts->word, number,','(insn, tables, fields, row, parts->word, number,')
    if 'frag' in n:
        i=h.index('		to = x86_put_wide(to,',h.index('X86_FUNCTION(put_strings)'))
        j=h.index('	}',i)
        h=h[:i]+'''		const x86_word_wide *w = wides + x86_entry((uint32_t)(slots[0] >> 32), word);
		if (writer == X86_PLAIN) {
			memcpy(to, w->text, 16);
			memset(to + 16, 0, 16);
			return;
		}
		to = x86_put_wide(to, w);
'''+h[j:]
    if 'join' in n:
        # Snapshot both the mnemonic and the slots before aliased stores.
        a=h.index('	if (output == X86_DETAIL && WORD_LIKELY(insn->detail')
        h=h[:a]+'''	char name[16];
	memcpy(name, row->mnemonic, 16);
'''+h[a:].replace('memcpy(insn->mnemonic, row->mnemonic, sizeof(row->mnemonic));','memcpy(insn->mnemonic, name, 16);')
    if 'view' in n:
        # Static const generated tables cannot overlap public storage.
        h=h.replace('const x86_word_row *row,','const x86_word_row *restrict row,')
        h=h.replace('cs_detail *detail, const struct X86_TABLES','cs_detail *restrict detail, const struct X86_TABLES')
        h=h.replace('X86_FUNCTION(emit)(cs_insn *insn,','X86_FUNCTION(emit)(cs_insn *restrict insn,')
    if 'addr' in n:
        h=h.replace('if (split_map) {','if (X86_WIDE || split_map) {')
    if 'copy' in n:
        h=h.replace('x86_write_header(insn, id, where, length, at, masked);','insn->id=id; insn->address=where; insn->size=length; copy_insn_bytes(insn,at,true);')
    if 'cursor' in n:
        a=h.index('			x86_write_header(insn, id, where, length, at, masked);')
        b=h.index('			*code = at + length;',a)
        e=h.index('			return true;',b)
        h=h[:a]+h[b:e]+h[a:b]+h[e:]
    if 'flat' in n:
        h=h.replace('bytes = WORD_CHOICE(rex) ? bytes >> 8 : bytes;', 'if (rex) bytes >>= 8;')
        h=h.replace('WORD_CHOICE(rex) ? ((first & 15) + 1) * 512 : 0;', 'rex ? ((first & 15) + 1) * 512 : 0;')
    if 'root' in n:
        # Read address and plan speculatively at fixed offsets, then select by REX.
        a=h.index('		const bool rex = X86_WIDE && (first & 0xf0) == 0x40;')
        b=h.index('		id = ids[',a)
        h=h[:a]+'''		const bool rex = (first & 0xf0) == 0x40;
		const unsigned base = ((first & 15)+1)*512;
		uint32_t modrm,plan;
		const uint32_t plan1=x86_scan64.primary[first&255],plan2=x86_scan64.primary[base+(first>>8&255)];
		const uint32_t l1=lengths[first>>8&2047],l2=lengths[first>>16&2047];
		bytes=WORD_CHOICE(rex)? bytes>>8 : bytes;
		if (WORD_UNLIKELY((bytes&255)==15)) {
			plan=x86_scan64.primary[(rex?base:0)+256+(bytes>>8&255)];
			modrm=bytes>>16;
			length=rex+((plan>>3)&15)+(plan&lengths[modrm&2047]);
		} else {
			plan=WORD_CHOICE(rex)?plan2:plan1;
			length=WORD_CHOICE(rex)? 1+((plan2>>3)&15)+(plan2&l2): ((plan1>>3)&15)+(plan1&l1);
			modrm=bytes>>8;
		}
		const uint16_t *ids=x86_scan64.ids;
'''+h[b:]
        # x32 still needs its own reader, restore it by inclusion below.
    if 'half' in n:
        h=h.replace('		id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];','		id = (plan&0xff00) ? ids[(plan >> 16) + ((plan >> 8) & modrm & 255)] : plan>>16;')
    if 'tail' in n:
        h=h.replace('const uint32_t bits = x86_scan64.vex_shape[opcode];','const uint32_t bits = x86_scan64.vex_shape[opcode];\n	if (WORD_LIKELY(bits==14)) return 3+three+tail;')
    if 'plan' in n:
        # C5: shape 14 needs only address length. Bookend the immediate and zero-ModRM cases in the generator.
        h=h.replace('const uint32_t bits = x86_scan64.vex_shape[opcode];','if (opcode==0x77) return 3+three;\n	const uint32_t bits = x86_scan64.vex_shape[opcode];')
        h=h.replace('return 3 + three + (bits & 1) + ((bits >> 1) & tail);','return 3 + three + (bits & 1) + tail;')
    if 'pack' in n:
        h=h.replace('const uint32_t plan =\n		x86_scan64.vex[header | opcode << 5 | memory << 4];','const uint16_t *plans=(const uint16_t *)word_opaque(x86_scan64.vex);\n	const uint32_t plan = plans[header | opcode << 5 | memory << 4];')
    if 'swap' in n:
        h=h.replace('return (const struct X86_TABLES *)word_opaque(&X86_TABLES);','return &X86_TABLES;')
        c=c.replace('#include "../../WordTemplateOutput.h"', '#include "../../WordTemplateOutput.h"\n#define word_table(p) (p)')
    if 'top' in n:
        s=(src/'WordTemplateOutput.h').read_text()
        i=s.index('		const uint8x16_t head = ')
        j=s.index('		vst1q_u8(dst, reads);',i)
        s=s[:i]+'''		const uint8x16_t head = vextq_u8(empty, vld1q_u8(src+offsetof(cs_word_detail,regs_read_count)),8);
		const uint16x8_t last = vsetq_lane_u16(record->regs_write[3],vdupq_n_u16(0),0);
		const uint8x16_t group = vextq_u8(empty, vld1q_u8(src+offsetof(cs_word_detail,regs_write_count)),8);
		uint16_t pair;
		memcpy(&pair, in+offsetof(cs_word_detail,groups_count),2);
		const uint8x16_t tail = vextq_u8(empty,vreinterpretq_u8_u16(vsetq_lane_u16(pair,vdupq_n_u16(0),0)),7);
'''+s[j:].replace('vreinterpretq_u8_u64(tail)','tail')
        c=c.replace('#include "../../WordTemplateOutput.h"',s)
    return guards(*nextprobe(*new(h,c,n),n),n)
def cross(name,path):
    s=(src/path).read_text()
    if path=='cs.c':
        a=s.index('	/* With built-in callbacks and no output')
        b=s.index('#endif',a)
        if 'noscan' in name:s=s[:a]+s[b:]
        if 'off' in name:
            t=s[a:b]
            s=s[:a]+'''	if (handle->no_text && constructed && !handle->detail_opt && !insn->detail &&
	    scan_builtins(handle,code,size,insn,insn_size))
		return true;
'''+s[b:]
            i=s.index('/* Keep the generic copy')
            s=s[:i]+'''static __attribute__((noinline)) bool scan_builtins(cs_struct *handle,const uint8_t *code,size_t size,cs_insn *insn,uint16_t *insn_size)
{
'''+t[t.index('		uint16_t length'):t.rindex('	}')]+'''	return false;
}
'''+s[i:]
        if 'early' in name:s=s.replace('if (constructed && handle->no_text && !handle->detail_opt &&','if (handle->no_text && constructed && !handle->detail_opt &&')
        if 'native' in name:
            s=s.replace('MCInst_InitStorage(&mci, handle->arch, false);\n	else\n		MCInst_Init(&mci, handle->arch);','''{
			MCInst_InitX86(&mci);
			memset(mci.tied_op_idx,-1,sizeof(mci.tied_op_idx));
		}
	else
		MCInst_Init(&mci, handle->arch);''')
    else:
        arm='ARM/' in path
        if 'slot' in name:
            title,upper=('ARM','ARM') if arm else ('PPC','PPC')
            srcinc='../../Mapping.h'
            s=s.replace('#include "'+srcinc+'"','#include "Mapping.h"\n#define '+title+'_get_detail_op '+title+'_local_slot\nstatic inline DEFINE_get_detail_op('+title.lower()+','+title+','+upper+');')
            assert 'local_slot' in s
        if 'meta' in name or 'skip' in name:
            a=s.index('	map_implicit_reads(MI, arm_insns);' if arm else '		map_implicit_reads(MI, ppc_insns);',s.index('void ARM_set_instr_map_data' if arm else 'static void PPC_map_detail'))
            b=s.index('map_groups(MI, ',a)
            e=s.index(';',b)+1
            tbl='arm_insns' if arm else 'ppc_insns'
            code='''
	const insn_map *r = &'''+tbl+'''[MCInst_getOpcode(MI)];
	cs_detail *out = MI->flat_insn->detail;
'''
            for field,f,fn in [('regs_use','regs_read','map_implicit_reads'),('regs_mod','regs_write','map_implicit_writes'),('groups','groups','map_groups')]:
                code+=f'''	if (r->{field}[0]) {{\n'''
                if 'meta' in name:
                    code+=f'''		if (!out->{f}_count && !r->{field}[1]) {{
			out->{f}[0] = r->{field}[0];
			out->{f}_count = 1;
		}} else\n'''
                code+=f'''		{fn}(MI, {tbl});
	}}
'''
                if arm and f=='regs_write':code+='	ARM_check_updates_flags(MI);\n'
            if 'skip' in name:code=code.replace('	cs_detail *out = MI->flat_insn->detail;','')
            s=s[:a]+code+s[e:]
        if 'alias' in name and not arm:s='#define CAPSTONE_ARM_INLINE_ALIAS_DETAILS\n'+s
    return s

import platform
a=platform.machine()=='aarch64'
for name in dict.fromkeys(("control pairchk maskchk soft guard optchk small honest equal ccmp fuse thru pairchkmergetop softmergetop cmpmergetop ccmpmergetop optchkmergetop honestmergetop predroot vecroot vecpairchk predpairchk predplanid predsplitter predpick predsave predshortcut predpublish" if a else "control reuse frag reusefrag").split()):
    c = (src / arch).read_text()
    orig=(src / "arch/X86/X86WordDecode.h").read_text()
    h,c = edit(orig,c,name)
    obj=compile_one(name,arch,c,"#if X86_WIDE\n"+h+"#else\n"+orig+"#endif\n")
    link(name,[obj])
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",obj],stdout=f,check=True)
