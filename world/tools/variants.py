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


link("word")
arch = "arch/X86/X86WordDecoder.c"

import re,platform
def snap(n,obj,symbols):
    out=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
    (asm/(n+'.asm')).write_text('\n'.join(k for k in out.split('\n\n') if any(f'<{fn}>:' in k for fn in symbols)))

def armop(a,n):
    assert n in ['check', 'row', 'first', 'firstrow', 'seed', 'seedrow', 'seedfirst', 'pcrow']
    if 'row' in n or n=='seedfirst':
        i=a.index('const arm_suppl_info *suppl = map_get_suppl_info(MI, arm_insns);')
        j=a.index('if (suppl->mem_acc',i)
        a=a[:i]+'''const arm_suppl_info *suppl =
		&arm_insns[MCInst_getOpcode(MI)].suppl_info.arm;
	'''+a[j:]
    if 'first' in n:
        i=a.index('static void ARM_post_index_detection(MCInst *MI)')
        j=a.index('/// Decodes the asm string',i)
        t=a[i:j].replace('static void ARM_post_index_detection','static unsigned ARM_post_index_detection')
        t=t.replace('return;','return 0;',1)
        t=t.replace('int i = 0;', 'unsigned i = 0;',1)
        t=t.replace('return;', 'return i;',2)
        t=t.replace('ARM_dec_op_count(MI);','ARM_dec_op_count(MI);\n\treturn i;')
        t=t.replace('void ARM_check_mem_access_validity(MCInst *MI)','static void ARM_check_mem_access_validity(MCInst *MI, unsigned start)')
        t=t.replace('if (!detail_is_set(MI))','if (!detail_is_set(MI) || start >= ARM_get_detail(MI)->op_count)')
        t=t.replace('for (int i = 0;', 'for (unsigned i = start;')
        a=a[:i]+t+a[j:]
        a=a.replace('ARM_post_index_detection(MI);\n\t\tARM_check_mem_access_validity(MI);','''const unsigned first = ARM_post_index_detection(MI);
		ARM_check_mem_access_validity(MI, first);''')
    if 'seed' in n:
        i=a.index('static const cs_arm_op arm_empty_operands[]')
        j=a.index('typedef char ARMOperandDefaultsCoverSlots',i)
        t=a[i:j].replace('static const cs_arm_op arm_empty_operands[] = {','''static const cs_detail arm_empty_detail = {
	.arm = { .cc = ARMCC_UNDEF,
		 .vcc = ARMVCC_None,
		 .operands = {''').replace('\n};','\n\t\t } }\n};')
        j=a.index('void ARM_setup_op(cs_arm_op *op)',j)
        k=a.index('#else',j)
        a=a[:i]+t+'''void ARM_setup_op(cs_arm_op *op)
{
	memcpy(op, arm_empty_detail.arm.operands, sizeof(*op));
}

void ARM_init_cs_detail(MCInst *MI)
{
	if (!detail_is_set(MI))
		return;
	memcpy(get_detail(MI), &arm_empty_detail,
	       offsetof(cs_detail, arm) + sizeof(cs_arm));
}
'''+a[k:]
    if n=='pcrow':
        i=a.index('/// Check if PC is updated')
        j=a.index('/// Adds group to the instruction',i)
        a=a[:i]+a[j:]
        a=a.replace('check_pop_return(MI);\n\tcheck_writes_to_pc(MI);','''const cs_arm *arm = ARM_get_detail(MI);
	bool ret = false, jump = false;
	for (unsigned i = 0; i < arm->op_count; i++) {
		const cs_arm_op *op = &arm->operands[i];
		if (op->type != ARM_OP_REG || op->reg != ARM_REG_PC)
			continue;
		ret = MI->flat_insn->id == ARM_INS_POP ||
		      MI->flat_insn->alias_id == ARM_INS_ALIAS_POP;
		if (op->access & CS_AC_WRITE) {
			jump = true;
			break;
		}
	}
	if (ret)
		add_group(MI, ARM_GRP_RET);
	if (jump)
		add_group(MI, ARM_GRP_JUMP);''')
    return a


def fuseop(a,n):
    assert n in ['check', 'fuse', 'fuserow', 'fold', 'foldrow']
    if n=='check':return a
    i=a.index('/// Check if PC is updated from stack.')
    j=a.index('unsigned Opcode = MI->flat_insn->id;',i)
    if 'fold' in n:
        a=a[:i]+'''static void ARM_add_cs_groups(MCInst *MI, bool pc, bool jump)
{
	if (pc && (MI->flat_insn->id == ARM_INS_POP ||
		   MI->flat_insn->alias_id == ARM_INS_ALIAS_POP))
		add_group(MI, ARM_GRP_RET);
	if (jump)
		add_group(MI, ARM_GRP_JUMP);
	'''+a[j:]
    i=a.index('static void ARM_post_index_detection(MCInst *MI)')
    j=a.index('/* A trailing memory',i)
    a=a[:i]+'''static void ARM_try_post_index(MCInst *MI, unsigned i)
{
	if (ARM_get_detail(MI)->post_index)
		return;
	'''+a[j:]
    i=a.index('void ARM_check_mem_access_validity(MCInst *MI)')
    j=a.index('/// Decodes the asm string',i)
    t='''static void ARM_postprocess_operands(MCInst *MI)
{
	cs_arm *arm = ARM_get_detail(MI);
	bool look_for_mem = detail_is_set(MI);
	cs_ac_type access = CS_AC_INVALID;
	bool pc = false, jump = false;
	for (unsigned i = 0; i < arm->op_count; ++i) {
		cs_arm_op *op = &arm->operands[i];
		if (op->type == ARM_OP_REG && op->reg == ARM_REG_PC) {
			pc = true;
			jump |= (op->access & CS_AC_WRITE) != 0;
		}
		if (!(op->type & ARM_OP_MEM))
			continue;
		if (look_for_mem) {
			look_for_mem = false;
			ARM_try_post_index(MI, i);
#ifndef CAPSTONE_DIET
			const arm_suppl_info *suppl = map_get_suppl_info(MI, arm_insns);
			CS_ASSERT_RET(suppl);
			access = suppl->mem_acc;
#endif
		}
		if (access != CS_AC_INVALID && op->type == ARM_OP_MEM &&
		    op->access != access) {
			op->access = access;
			access = CS_AC_INVALID;
		}
	}
	ARM_add_cs_groups(MI, pc, jump);
}

'''
    if 'row' in n:
        t=t.replace('''const arm_suppl_info *suppl = map_get_suppl_info(MI, arm_insns);
			CS_ASSERT_RET(suppl);
			access = suppl->mem_acc;''','''access = arm_insns[MCInst_getOpcode(MI)].suppl_info.arm.mem_acc;''')
    if 'fuse' in n:
        t=t.replace('bool look_for_mem = detail_is_set(MI);','if (!detail_is_set(MI))\n\t\treturn;\n\tbool look_for_mem = true;')
        t=t[:t.index('bool pc =')] + t[t.index('for (unsigned i = '):]
        t=t[:t.index('if (op->type == ARM_OP_REG')] + t[t.index('if (!(op->type & ARM_OP_MEM))'):]
        t=t.replace('#endif\n\t\t}', '#endif\n\t\t\tif (access == CS_AC_INVALID)\n\t\t\t\treturn;\n\t\t}')
        t=t.replace('access != CS_AC_INVALID && ', '').replace('\t\t\taccess = CS_AC_INVALID;', '\t\t\treturn;')
        t=t.replace('\tARM_add_cs_groups(MI, pc, jump);\n','')
    a=a[:i]+t+a[j:]
    a=a.replace('ARM_post_index_detection(MI);\n\t\tARM_check_mem_access_validity(MI);\n\t\tARM_add_cs_groups(MI);','ARM_postprocess_operands(MI);'+ ('\n\t\tARM_add_cs_groups(MI);' if 'fuse' in n else ''))
    return a


def simdop(a, n):
    if n == 'control':
        return a
    assert n in ['rexwidth', 'rexflat', 'vexcommon']
    if n == 'vexcommon':
        i = a.index('const uint32_t bits = x86_scan64.vex_shape[opcode];',a.index('X86_FUNCTION(vex_scan)'))
        j = a.index('return 3 + three + (bits & 1)',i)
        a=a[:j]+'''if (WORD_LIKELY(bits == 14))
		return 3 + three + tail;
	'''+a[j:]
        return a
    i=a.index('const uint32_t b = plans[bank + (first >> 8 & 255)];',a.index('X86_FUNCTION(primary_parallel)'))
    j=a.index('const uint32_t tail_a',i)
    base='''const uint32_t second = first >> 8 & 255;
	const uint32_t b = plans[bank + second];
	'''
    if n == 'rexwidth':
        base+='''/* Length is a function of opcode and REX.W only. All eight
	 * register-extension banks of a width have identical length
	 * fields. ID selection still uses the entire REX nibble. */
	const uint32_t width_plan = plans[512 + ((first & 8) << 9) + second];
	'''
    else:
        base+='''/* Only MOV B8..BF grows (by four) with W. Validate this
	 * property for every plan in the generator before landing. */
	const uint32_t width_plan = plans[second];
	const unsigned extra = (first & 0xf808) == 0xb808 ? 4u : 0u;
	'''
    a=a[:i]+base+a[j:]
    target='1 + ((b >> 3) & 15) + (b & tail_b)'
    assert a.count(target)==1
    return a.replace(target,'1 + ((width_plan >> 3) & 15) + (width_plan & tail_b)' + (' + extra' if n == 'rexflat' else ''))


def peop(a, n):
    assert n in ['short32', 'mask32', 'maskshort32']
    if "short" in n:
        i = a.index("if ((X86_WIDE || output == X86_DETAIL) && ")
        j = a.index(" {", i)
        assert "(choice & X86_ROW_SHORT)" in a[i:j]
        a = a[:i] + "if (choice & X86_ROW_SHORT)" + a[j:]
    if "mask" in n:
        i = a.index("x86_put_header(insn, row->id, where,", a.index("if (WORD_LIKELY(row))"))
        j = a.index(";", i)
        assert "parts.length, at)" in a[i:j]
        a = a[:i] + a[i:j].replace("x86_put_header", "x86_write_header").replace("parts.length, at)", "parts.length, at, masked)") + a[j:]
        i = a.index("#undef X86_DEFINE_NEXT")
        a = a[:i] + """#if !X86_WIDE && defined(X86_SVE_SCAN)
X86_SVE_SCAN X86_DEFINE_NEXT(PredText, X86_TEXT, Text, true, false)
X86_SVE_SCAN X86_DEFINE_NEXT(PredDetail, X86_DETAIL, Detail, true, false)
#endif
""" + a[i:]
        i = a.index("#ifdef X86_WORD_WIDE_DETAIL", a.index("static x86_word_iter X86_FUNCTION(select)"))
        a = a[:i] + """#if !X86_WIDE && defined(X86_SVE_SCAN)
	if (getauxval(AT_HWCAP) & HWCAP_SVE)
		return handle->detail_opt ? X86_FUNCTION(nextPredDetail) :
					    X86_FUNCTION(nextPredText);
#endif
""" + a[i:]
    return a

def armcost(a,n):
    if n.startswith(('fuse','fold')):return fuseop(a,n)
    return armop(a,n)

def xcost(h,n):
    if n in ['ack','ackmask']:
        # Keep recovery from every nonzero code; avoid a store on healthy handles.
        if n=='ackmask':
            h=peop(h,'mask32')
        assert h.count('handle->errnum = CS_ERR_OK;') == 4
        return h.replace('handle->errnum = CS_ERR_OK;', 'if (WORD_UNLIKELY(handle->errnum != CS_ERR_OK)) handle->errnum = CS_ERR_OK;')
    if n=='control':return h
    if n in ['rexflat','rexwidth','vexcommon']:return simdop(h,n)
    return peop(h,n)

ag,arm,x86=(['check', 'first', 'row', 'firstrow', 'pcrow', 'seed', 'fuse', 'fuserow', 'fold', 'foldrow'], ['control', 'short32', 'mask32', 'maskshort32', 'ack', 'ackmask', 'rexwidth', 'rexflat', 'vexcommon'], ['control', 'short32', 'ack', 'vexcommon'])
path='arch/ARM/ARMMapping.c'
a=(src/path).read_text()
def verify(name, target='arm'):
    root=build/'word'
    line=sp.check_output(['ninja','-C',root,'-t','commands','records'],text=True).splitlines()[-1]
    cmd=shlex.split(line)
    cmd=cmd[cmd.index('&&')+1:]
    cmd=cmd[:cmd.index('&&')]
    cmd[cmd.index('capstone/libcapstone.a')]=str(archive(name).resolve())
    exe=build/('record-'+name)
    cmd[cmd.index('-o')+1]=str(exe.resolve())
    sp.run(cmd,cwd=root,check=True)
    if target=='x86':
        rr=[]
        if name in ('control','short32','mask32','maskshort32','ack','ackmask'):
            rr+=[('x32','putty-pe32'),('x32','i386-bash')]
        if name in ('control','rexwidth','rexflat','vexcommon','ack'):
            rr+=[('x64','simd64-synthetic'),('x64','putty-amd64')]
        records=''.join(sp.check_output([exe,backend,'samples/'+sample+'.text'],text=True) for backend,sample in rr)
        (asm/('x86-'+name+'.txt')).write_text(records)
        assert len(records.splitlines())==len(rr)*8
        if name!='control':
            ref=(asm/'x86-control.txt').read_text().splitlines(keepends=True)
            assert records==''.join(line for line in ref if line.split()[0] in {pair[0] for pair in rr})
        return
    records=''.join(sp.check_output([exe,backend,'samples/'+backend+'-bash.text'],text=True) for backend in ('armel','armhf'))
    (asm/('arm-'+name+'.txt')).write_text(records)
    expected=''.join(l for l in (asm/'records-word.txt').read_text().splitlines(keepends=True) if l.startswith(('armel ','armhf ')))
    assert len(expected.splitlines())==16 and records==expected
for n in ag:
    aa=armcost(a,n)
    assert n=='check' or aa!=a
    obj=compile_one(n,path,aa)
    link(n,[obj])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    verify(n)
    archive(n).unlink()
    snap(n,obj,['ARM_printer','ARM_postprocess_operands','ARM_check_mem_access_validity','ARM_add_cs_groups','ARM_getInstruction','ARM_set_instr_map_data','ARM_init_cs_detail','ARM_check_updates_flags'])
c=(src/arch).read_text()
h=(src/'arch/X86/X86WordDecode.h').read_text()
for n in (x86 if platform.machine()=='x86_64' else arm):
    hh=xcost(h,n)
    assert n=='control' or hh!=h
    obj=compile_one(n,arch,c,hh)
    link(n,[obj])
    if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    verify(n,'x86')
    archive(n).unlink()
    snap(n,obj,['x32_nextText','x32_nextPredText','x32_nextPredDetail','x32_nextID','x32_nextDetail','x32_nextVector','x32_nextMasked','x32_nextPredicated','x64_nextPredicated','x64_nextParallel'])
