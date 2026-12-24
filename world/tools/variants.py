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
def experiment(src,n):
    a=src/'arch/X86'
    c=(a/'X86WordDecoder.c').read_text()
    h=(a/'X86WordDecode.h').read_text()
    e=(a/'X86PlainEvexOutput.c').read_text()
    r=(a/'X86VectorRegisterOutput.h').read_text()
    if 'reg' in n or 'all' in n or 'load' in n or 'mem' in n or 'extract' in n:
        # Keep the simple writer and the word reader on the same existing admission.
        # In full builds the register bank is already available in the fallback TU.
        c=c.replace('#include "X86OutputOptions.h"','#include "X86OutputOptions.h"\n#include "X86SimpleOutput.h"\n#include "X86EvexAdmission.h"\n#include "X86GenSimpleOutput.inc"')
        i=h.index('		/* Use the existing register writer')
        j=h.index('		/* Only a full input window',i)
        cases=''
        if 'all'in n or 'reg'in n or 'extract'in n:
            cases='''if (code[5]>=0xc0) {
				ok=X86_writePlainEvexRegisters(handle, code, size, insn, &length);
				if (!ok && !(code[3]&16) && X86_EVEX_REGISTER_EXTRACT(((code[1]&15)<<8)|code[4]))
				  ok=X86_writeVectorOutput(code,size,insn,&length,x86_simple_registers[3],true);
			}'''
        else:cases='''if(code[5]>=0xc0) ok=X86_writePlainEvexRegisters(handle,code,size,insn,&length);'''
        if 'mem'in n or 'all'in n:
            cases+=''' else if (code[5]<0xc0) ok=X86_writeVectorOutput(code,size,insn,&length,x86_simple_registers[3],true);'''
        elif 'load'in n:
            cases+=''' else if(code[5]<0xc0 && (code[1]&15)==2 && code[4]==0x1a) ok=X86_writeEvexBroadcastPrechecked(code,size,insn,&length,x86_simple_registers[3]);'''
        h=h[:i]+'''		if (output==X86_DETAIL && size>=6 && X86_plainEvexMap(code)) {
			uint16_t length;
			bool ok=false;
			'''+cases+'''
			if (ok) {
				insn->address=address;
				return true;
			}
		}
'''+h[j:]
    if 'tokens'in n or 'tkn'in n:
        table=(a/'X86GenVectorOutput.inc').read_text().split('#ifdef X86_VECTOR_REGISTER_TOKENS')[1].split('#endif')[0]
        e=e.replace('#include "X86VectorRegisterOutput.h"','#define X86_VECTOR_REGISTER_TOKENS\n'+table+'\n#include "X86VectorRegisterOutput.h"')
    if 'inline'in n:
        # Inline only the existing plain register implementation into the already guarded rare path.
        f=(a/'X86PlainEvexRegisterImpl.h').read_text().replace('bool X86_writePlainEvexRegisters(', 'static inline __attribute__((always_inline)) bool tryRegisterOutput(')
        z=e[e.index('#include "X86SimpleOutput.h"'):e.index('#include "X86GenEvexRipMemory.inc"')]
        z=z.replace('#include "X86PlainEvexRegisterImpl.h"',f).replace('X86_OUTPUT_UNSUPPORTED(handle, false)','false').replace('#include "X86VectorRegisterOutput.h"',r).replace('static bool writeVectorRegisters','static inline __attribute__((always_inline)) bool writeVectorRegisters')
        if 'tokens' in n:z=z.replace('#include "X86VectorRegisterWriter.h"','')
        c=c.replace('#include "X86GenWordScan.inc"',z+'\n#include "X86GenWordScan.inc"')
        h=h.replace('X86_writePlainEvexRegisters(', 'tryRegisterOutput(')
        e=(a/'X86PlainEvexOutput.c').read_text()
    if 'force'in n:
        r=r.replace('static bool writeVectorRegisters','static inline __attribute__((always_inline)) bool writeVectorRegisters')
    if 'narrow'in n:
        r=r.replace('	memcpy(insn->bytes, code, len);','	memcpy(insn->bytes,code,4);memcpy(insn->bytes+len-4,code+len-4,4);')
        r=r.replace('	memcpy(x->opcode, code, prefix);','	memcpy(x->opcode,code,4);')
    if 'clear'in n:
        before='		memset(d, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));'
        r=r.replace(before,'''		char *clear = (char *)d;
		for (unsigned offset=0;offset<624;offset+=48) {
			memset(clear+offset,0,48);
		}''')
    if 'zero'in n:
        before='		memset(d, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));'
        r=r.replace(before,'''		char *clear = (char *)d;
		memset(clear,0,160);
		memset(clear+160,0,224);
		memset(clear+384,0,240);''')
    if 'late'in n:
        r=r.replace('	memset(insn->op_str, 0, sizeof(insn->op_str));','''	char *tail=insn->op_str+32;
	__asm__("" : "+r"(tail));
	memset(tail,0,sizeof(insn->op_str)-32);
	memset(insn->op_str,0,32);''')
    if 'fast'in n:
        f=(a/'X86VectorRegisterWriter.h').read_text()
        i=f.index('	*out++ = "xyz"')
        j=f.index('	return out;',i)+len('	return out;')
        f=f[:i]+'''	static const char tails[]=" mm0 mm1 mm2 mm3 mm4 mm5 mm6 mm7 mm8 mm9mm10mm11mm12mm13mm14mm15mm16mm17mm18mm19mm20mm21mm22mm23mm24mm25mm26mm27mm28mm29mm30mm31";
	const unsigned digits=(number>=10);
	memcpy(out+digits,tails+4*number,4);
	out[0]="xyz"[length_code];
	return out+4+digits;'''+f[j:]
        r=r.replace('#include "X86VectorRegisterWriter.h"',f)
    if 'inline' not in n:e=e.replace('#include "X86VectorRegisterOutput.h"',r)
    c=c.replace('#include "X86SimpleOutput.h"','#define X86_VEX_HEX_BYTE_PAIRS\n#include "X86SimpleOutput.h"\n#undef X86_VEX_HEX_BYTE_PAIRS')
    return h,c,e
def tune(src,n):
    a=src/'arch/X86'
    h,c,e=experiment(src,n)
    f=(a/'X86VectorFallback64.c').read_text()
    if 'ready' in n:
        # Prototype only: all old non-word callers keep their previous guards.
        i=f.index('    X86_writePlainEvexRegisters(handle, code, size, insn, insn_size))')
        f=f[:i]+'    !X86_OUTPUT_UNSUPPORTED(handle, false) &&\n\t'+f[i:]
        e=e.replace('X86_PLAIN_EVEX_UNSUPPORTED(handle, insn) X86_OUTPUT_UNSUPPORTED(handle, false)','X86_PLAIN_EVEX_UNSUPPORTED(handle, insn) false')
    if 'bank' in n:
        sig='bool tryWordEvex(const uint8_t *code, size_t size, cs_insn *insn, uint16_t *length)'
        call='X86_writeEvexMemoryDispatch(code, size, insn, length, x86_simple_registers[3])'
        if 'only' in n:call='X86_writeEvexBroadcastPrechecked(code, size, insn, length, x86_simple_registers[3])'
        if 'dual' in n:call='X86_writeVectorOutput(code,size,insn,length,x86_simple_registers[3],true)'
        f=f.replace('#include "X86GenSimpleOutput.inc"','#include "X86GenSimpleOutput.inc"\nCAPSTONE_INTERNAL '+sig+';\n'+sig+'{return '+call+';}')
        c=c.replace('#include "X86OutputOptions.h"','#include "X86OutputOptions.h"\n#include "X86EvexAdmission.h"\nCAPSTONE_INTERNAL '+sig+';')
        pred='code[5] < 0xc0'
        if 'only'in n:pred+=' && (code[1]&15)==2 && code[4]==0x1a'
        if 'dual'in n:pred='(code[5]<0xc0 || (!(code[3]&16) && X86_EVEX_REGISTER_EXTRACT(((code[1]&15)<<8)|code[4])))'
        i=h.index('		if (output == X86_DETAIL && size >= 6 && code[5] >= 0xc0')
        j=h.index('		/* Only a full input window',i)
        h=h[:i]+'''		if (output==X86_DETAIL && size>=6 && X86_plainEvexMap(code)) {
			uint16_t length;
			if ((code[5]>=0xc0 && X86_writePlainEvexRegisters(handle,code,size,insn,&length)) ||
				('''+pred+''' && tryWordEvex(code,size,insn,&length))) {
				insn->address=address;
				return true;
			}
		}
'''+h[j:]
    if 'detail' in n:
        # Detail first rather than interleave the clear with text.
        j=e.index('	if (insn->detail) {')
        k=e.index('#ifdef X86_VECTOR_REGISTER_TOKENS\n	if (row->immediate)',j)
        b=e[j:k]
        i=e.index('	memset(insn->mnemonic')
        e=e[:i]+'''#ifdef X86_VECTOR_REGISTER_TOKENS
	const struct X86SimpleRegister *bank = vector_register_tokens[ll];
	const struct X86SimpleRegister *first = &vector_register_tokens[first_ll][regs[0]];
	const struct X86SimpleRegister *second = &bank[regs[1]];
	const struct X86SimpleRegister *third = reg_count == 3 ? &bank[regs[2]] : NULL;
#endif
'''+b+e[i:e.index('	const struct X86SimpleRegister *bank',i)]+e[e.index('	char *out = appendVectorRegisterToken',i):j]+e[k:]
    return h,c,e,f

for name in "control ready readytokens readytokensforce readytokensforcedetail readytokensforcebank readytokensforcebankonly readytokensforcebankdual readytokensforcedetailbank readytokensforcedetailbankonly readytokensforcedetailbankdual readytokensforceload readytokensforcemem readytokensforceall".split():
    h,c,e,f=tune(src,name)
    objs=[compile_one(name,arch,c,h), compile_one(name,"arch/X86/X86PlainEvexOutput.c",e),compile_one(name,"arch/X86/X86VectorFallback64.c",f)]
    link(name,objs)
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",*objs],stdout=f,check=True)
