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
    aa="arch/AArch64/AArch64InstPrinter.c"
    arm="arch/ARM/ARMInstPrinter.c"
    rv="arch/RISCV/RISCVInstPrinter.c"
    stream="SStream.c"
    names=[aa,arm,rv,stream]
    result={}
    for k in names:
        s=(src/k).read_text()
        if k==aa:
            if 'tag' in n:
                a=(src/'arch/ARM/ARMMapping.h').read_text()
                a=a[a.index('static inline void ARM_printMarkup'):a.index('#else\n#define ARM_printMarkup')]
                s=s.replace('void printRegName(SStream',a+'\nvoid printRegName(SStream').replace('SStream_concat(O, "%s", markup("<imm:"));','ARM_printMarkup(O, "<imm:");')
            if 'join' in n:
                s=s.replace('SStream_concat(O, "%s%s", ', 'SStream_concat2(O, ')
            if 'stop'in n:
                s=s.replace('SStream_concat0(O, markup(">"));','if (getUseMarkup()) SStream_concat0(O, markup(">"));')
        if k==arm:
            if 'stop' in n:
                s=s.replace('SStream_concat0(O, markup(">"));','if (getUseMarkup()) SStream_concat0(O, markup(">"));')
            if 'join' in n:
                s=s.replace('SStream_concat(O, "%s%s", ', 'SStream_concat2(O, ')
            if 'shift' in n:
                s=s.replace('SStream_concat(O, "%s%d", "#", translateShiftImm(ShImm));','''if (cs_vsnprintf == cs_default_vsnprintf && !O->markup_stream) {
			unsigned off=translateShiftImm(ShImm);
			SStream_concat1(O,'#');
			SStream_concat_dec64(O,off,false);
		} else SStream_concat(O, "%s%d", "#", translateShiftImm(ShImm));''')
        if k==rv:
            if 'imm' in n:
                s=s.replace('printInt64(markup_OS(O, Markup_Immediate),','printInt64(O->markup_stream ? markup_OS(O, Markup_Immediate):O,').replace('printUInt64(markup_OS(O, Markup_Target),','printUInt64(O->markup_stream ? markup_OS(O, Markup_Target):O,').replace('printInt64(markup_OS(O, Markup_Target),','printInt64(O->markup_stream ? markup_OS(O, Markup_Target):O,')
            if 'gpr'in n:
                s=s.replace('RISCV_X0) &&\n	    name[2] == \'\\0\') {\n		SStream_concat0_small(O, name, 2);','RISCV_X0)) {\n		SStream_concat0_small(O,name,name[2] ? (name[3] ? 4 : 3) : 2);')
        if k==stream:
            if 'str' in n:
                s=s.replace('	va_start(ap, fmt);\n	ret = cs_vsnprintf','''	va_start(ap, fmt);
	if (cs_vsnprintf == cs_default_vsnprintf && fmt[0]=='%' && fmt[1]=='s' && !fmt[2]) {
		va_list copy;
		va_copy(copy,ap);
		const char *arg=va_arg(copy,const char *);
		va_end(copy);
		if (arg && !*arg) {
			va_end(ap);
			ss->buffer[ss->index]=0;
			SStream_close_markup(ss);
			return;
		}
	}
	ret = cs_vsnprintf''')
            if 'hex' in n:
                s=s.replace('		char buffer[19];', '''		if (value<=0xffff && ss->index<=sizeof(ss->buffer)-8) {
			char *to=ss->buffer+ss->index;
			static const char h[]="0123456789abcdef";
			if(negative)*to++='-';
			memcpy(to,"0x",2);to+=2;
			if(value>=4096)*to++=h[value>>12];
			if(value>=256)*to++=h[(value>>8)&15];
			if(value>=16)*to++=h[(value>>4)&15];
			*to++=h[value&15];*to=0;
			ss->index=(size_t)(to-ss->buffer);
			SStream_close_markup(ss);
			return;
		}
		char buffer[19];''')
            if 'dec' in n:
                s=s.replace('		char buffer[21];', '''		if (value<10 && ss->index<=sizeof(ss->buffer)-3) {
			size_t pos=ss->index;
			if(negative)ss->buffer[pos++]='-';
			ss->buffer[pos++]=(char)('0'+value);ss->buffer[pos]=0;
			ss->index=pos;
			SStream_close_markup(ss);
			return;
		}
		char buffer[21];''')
        if n=='control' or s!=(src/k).read_text():result[k]=s
    return result

for name in "control tag join tagjoin stop shift imm gpr immgpr str hex dec hexdec taghexdec tagjoinshiftimm tagjoinshiftimmhexdec tagshiftimmhexdec".split():
    objs=[compile_one(name,path,txt) for path,txt in experiment(src,name).items()]
    assert objs,name
    link(name,objs)
    if name=="control":
        assert (build/"world-control").read_bytes()==(build/"world-word").read_bytes()
