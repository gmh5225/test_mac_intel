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


def test_header(s, k):
    # Test whether the ID reader's masked append also helps full output.
    if 'mask' in k:
        s=s.replace('x86_put_header(insn, row->id, where,','x86_write_header(insn, row->id, where,').replace('parts.length, at);','parts.length, at, masked);')
        a=s.index('X86_MASKED X86_DEFINE_NEXT(Masked')
        s=s[:a]+'X86_MASKED X86_DEFINE_NEXT(Record, X86_DETAIL, Wide, true, false)\n'+s[a:]
        a=s.index('if (handle->detail_opt && __builtin_cpu_supports("avx2")')
        s=s[:a]+'''if (handle->detail_opt && __builtin_cpu_supports("avx512bw") &&
             __builtin_cpu_supports("avx512vl") && __builtin_cpu_supports("bmi2") &&
             __builtin_cpu_supports("avx2"))
            return X86_FUNCTION(nextRecord);
    '''+s[a:]
    if 'byte' in k or 'slot' in k or 'nosum' in k:
        a=s.index('\t\t\t\tparts.word |=')
        b=s.index('\t\t\t\tif (output',a)
        immediate=s[a:b]
        s=s[:a]+s[b:]
        j=s.index('\t\t\t\t\tX86_FUNCTION(emit)',s.index('} else {',a))
        if 'slot' in k:
            immediate='\t\t\t\tif (row->slot[3].shift == X86_WORD_IMMEDIATE) '+chr(92)+'\n'+immediate
        s=s[:j]+immediate+s[j:]
    if 'nosum' in k:
        a=s.index('const uint64_t number =',s.index('X86_FUNCTION(emit)'))
        b=s.index('X86_FUNCTION(number)',a)
        s=s[:b]+'''compact && !(control & (X86_CONTROL_IMMEDIATE | X86_CONTROL_TARGET)) ? 0 :
        '''+s[b:]
    if k=='zlmask':
        s=s.replace('X86_MASKED X86_DEFINE_NEXT(Record','__attribute__((target("avx512bw,avx512vl,bmi2,avx512f"), min_vector_width(512))) X86_DEFINE_NEXT(Record')
    return s


link('base')
x86 = src / 'arch/X86'
s = (x86 / 'X86WordDecode.h').read_text()
c = (x86 / 'X86WordDecoder.c').read_text()
for name in ('control','byte','slot','nosum','zlmask','masked','maskedbyte','maskedslot','maskednosum'):
    h=test_header(s,name)
    assert (name=='control')==(s==h)
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',c,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
def acompile(name,n,flags):
    path='arch/AArch64/AArch64'+n+'.c'
    txt=(src/path).read_text()
    if 'copy' in name and n=='Mapping':
        txt=txt.replace('defined(CAPSTONE_AARCH64_FOUR_OUTPUT)) &&','1) &&')
    return compile_one(name,path,flags+txt)
for name in ('inline','copy','inlinecopy','alias'):
    flags='#define CAPSTONE_ARM_INLINE_ALIAS_DETAILS\n' if name!='copy' else ''
    mapping=flags if name!='alias' else ''
    link(name, [acompile(name,'Mapping',mapping),acompile(name,'InstPrinter',flags)])
c=(src/'cs.c').read_text()
c=c.replace('#ifdef CS_MIPS_VISIBLE_OPERANDS','#if defined(CS_MIPS_VISIBLE_OPERANDS) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)')
c=c.replace('code, known_length);','code, known_length || private_stream);')
link('local',[compile_one('local','cs.c',c)])
