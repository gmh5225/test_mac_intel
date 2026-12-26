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
def variants(src,name):
    import re
    a=src/'arch/X86'
    c=(a/'X86WordDecoder.c').read_text()
    h=(a/'X86WordDecode.h').read_text()
    e=(a/'X86PlainEvexOutput.c').read_text()
    r=(a/'X86VectorRegisterOutput.h').read_text()
    p=(a/'X86PlainEvexRegisterImpl.h').read_text()
    if 'flat' in name:
        tables=(a/'X86GenPlainEvexRegisterOutput.inc').read_text()
        def ints(t):return list(map(int,re.findall(r'\d+',t)))
        op=ints(tables.split('[3][256] = {')[1].split('};')[0])
        keys=ints(tables.split('[][24] = {')[1].split('};')[0])
        assert len(op)==768 and len(keys)==24*(max(op)+1)
        direct='static const uint16_t plain_rows[3][256][24] = {\n'
        for m in range(3):
            direct+='{\n'
            for idx in op[256*m:256*(m+1)]:
                direct+='{'+','.join(map(str,keys[idx*24:idx*24+24]))+'},\n'
            direct+='},\n'
        direct+='};\n'
        p=p.replace('#include "X86GenPlainEvexRegisterOutput.inc"', '#include "X86GenPlainEvexRegisterOutput.inc"\n'+direct)
        p=p.replace('const unsigned prefix = plain_evex_opcodes[map - 1][code[4]];','').replace('plain_evex_prefixes[prefix]', 'plain_rows[map - 1][code[4]]')
    if 'extract' in name or 'extra' in name:
        z=(a/'X86GenVectorOutput.inc').read_text()
        extract=z[z.index('static const struct VectorOutputRow evex_output_rows'):z.index('static const struct VectorOutputRow vex_indexed_rows')]
        # Use the same successful extract cases, reserved source bits and width rules as writeEvexOutput.
        p='#include "X86EvexAdmission.h"\n'+extract+'\n'+p
        at=p.index('	if (!row)')
        p=p[:at]+'''	if (!row) {
		const unsigned key = (map<<8)|code[4];
		if (!X86_EVEX_REGISTER_EXTRACT(key) || size<7 || (flags&3)!=1 ||
		    X86_EVEX_EXTRACT_SOURCE_REJECTS(code))
			return false;
		const struct VectorOutputRow *extract = evexOutputRow(key,w,ll);
		if(!extract) return false;
		const unsigned rx=(~(unsigned)code[1]>>5)&7;
		const unsigned pair[]={(code[5]&7)|((rx&3)<<3),
			((code[5]>>3)&7)|((rx&4)<<1)|(~(unsigned)code[1]&16)};
		return writeVectorRegisters(code,insn,insn_size,extract,4,ll,0x40|(w<<3)|rx,
						    (key&2)!=0,pair,2);
	}
'''+p[p.index('	const struct EvexRegisterOutput *record',at):]
    if 'shift' in name or 'extra' in name:
        p='#include "X86GenEvexShiftOutput.inc"\n'+p
        at=p.index('	if (!row)')
        p=p[:at]+'''	if (!row && (code[1]&0x9f)==0x91 && (flags&3)==1 &&
			size>=7 && code[4]>=0x71 && code[4]<=0x73) {
		const unsigned plan=evex_shift_plans[code[4]-0x71][(code[5]>>3)&7][w*3+ll];
		if (!plan) return false;
		const unsigned rx=(~(unsigned)code[1]>>5)&7;
		const unsigned regs[]={((~flags>>3)&15)|((~p2&8)<<1),
			(code[5]&7)|((rx&3)<<3)};
		return writeVectorRegisters(code,insn,insn_size,&evex_shift_rows[plan-1],
						4,ll,0x40|(w<<3)|rx,ll,regs,2);
	}
'''+p[at:]
    if 'mem' in name:
        c=c.replace('#include "X86OutputOptions.h"', '#include "X86OutputOptions.h"\n#define X86_VEX_HEX_BYTE_PAIRS\n#include "X86SimpleOutput.h"\n#undef X86_VEX_HEX_BYTE_PAIRS\n#include "X86GenSimpleOutput.inc"')
        i=h.index('		if (output == X86_DETAIL && size >= 6')
        j=h.index('		/* Only a full input window',i)
        h=h[:i]+'''		if (output == X86_DETAIL && size >= 6 && X86_plainEvexMap(code)) {
			uint16_t length;
			if (code[5]>=0xc0 ?
			    X86_writeAdmittedEvexRegisters(code,size,insn,&length) :
			    X86_writeEvexMemoryDispatch(code,size,insn,&length,x86_simple_registers[3])) {
				insn->address=address;
				return true;
			}
		}
'''+h[j:]
    if 'imm' in name:
        # Token text is the default unsigned spelling, zero padded. No change to the immediate itself.
        v=['", '+ (str(n) if n<10 else hex(n)) + '"' for n in range(256)]
        i=r.index('	memcpy(out, ", ", 2);')
        j=r.index('\n}',i)
        r=r[:i]+'	static const char immediate[256][8] = {\n'+', '.join(v)+'};\n	memcpy(out,immediate[value],8);'+r[j:]
    if 'slots' in name:
        # Aggregate per-register stores independently. Only on the supported little-endian public ABI.
        i=r.index('	op->type = X86_OP_REG;')
        j=r.index('\n}',i)
        r=r[:i]+'''	uint64_t pair[2]={X86_OP_REG,reg->reg};
	uint64_t properties=(uint64_t)(16<<width)|((uint64_t)access<<32);
	_Static_assert(offsetof(cs_x86_op,reg)==8 && offsetof(cs_x86_op,access)==offsetof(cs_x86_op,size)+4,"operand layout");
	memcpy(op,pair,sizeof(pair));
	memcpy((char*)op+offsetof(cs_x86_op,size),&properties,8);'''+r[j:]
    if 'clean' in name:
        r=r.replace('memset(d, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));','__builtin_memset_inline(d, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));')
    e=e.replace('#include "X86PlainEvexRegisterImpl.h"',p).replace('#include "X86VectorRegisterOutput.h"',r)
    return c,h,e

for name in "control flat imm slots clean extract shift extra mem memextra flatextra immextra flatimmextra flatimmextra_mem".split():
    c,h,e=variants(src,name)
    objs=[compile_one(name,"arch/X86/X86PlainEvexOutput.c",e)]
    if 'mem' in name or name=='control':
        objs+=[compile_one(name,arch,c,h)]
    link(name,objs)
    if name=="control": assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
    with (asm / (name + ".asm")).open("wb") as f:
        sp.run(["llvm-objdump-18","-dr","--no-show-raw-insn",*objs],stdout=f,check=True)
