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
    return h,c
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
for name in ("control reuse reusefrag reusejoin frag top reusetop reusetopfrag view swap addr addrcursor copy cursor addrflat root addrhalf addrpack tail" if a else "control reuse frag reusefrag").split():
    c = (src / arch).read_text()
    orig=(src / "arch/X86/X86WordDecode.h").read_text()
    h,c = edit(orig,c,name)
    obj=compile_one(name,arch,c,"#if X86_WIDE\n"+h+"#else\n"+orig+"#endif\n")
    link(name,[obj])
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",obj],stdout=f,check=True)
for name in "rebuild noscan off native early slot meta slotmeta skip slotalias".split():
    paths=["cs.c"] if name in ["rebuild","off","early","native","noscan"] else ["arch/ARM/ARMMapping.c","arch/PowerPC/PPCMapping.c"]
    objs=[compile_one(name,p,cross(name,p)) for p in paths]
    link(name,objs)
    if name=='rebuild':assert (build/"world-rebuild").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",*objs],stdout=f,check=True)
