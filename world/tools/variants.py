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
def extend_gen(s):
    a=s.index('constexpr uint64_t vectorFields')
    s=s[:a]+'''/// One mandatory prefix with an optional REX, 0F and a ModR/M.
/// No assumption that a scan ID implies a particular output row. Keep
/// register and memory separate; check every extension, address and guard.
/// Slot indices (including the immediate byte) are filled after selection.
template <class Tables> void prefixRows(Writer &out, const Tables &t)
{
    std::vector<uint16_t> rows(3 * 1024);
    size_t accepted = 0;
    for (unsigned g = 0; g < 3; ++g) {
        const unsigned pre = g ? g << X86_WORD_REPEAT : 1u << X86_WORD_OPSIZE;
        for (unsigned i = 0; i < 256; ++i) {
            const unsigned root = 256 + i;
            const unsigned op = t.opcodes[root];
            if ((op & (X86_OPCODE_OTHER | X86_OPCODE_GROUP3)) ||
                !(op & X86_OPCODE_MODRM) ||
                dependencies<true>(t, t.rows_root[root]) >> 16)
                continue;
            for (unsigned w = 0; w < 2; ++w) {
                const unsigned imm = op >> X86_OPCODE_IMMEDIATE_SHIFT(w+(g?0:2)) & 15;
                if (imm > 1)
                    continue;
                for (unsigned mem = 0; mem < 2; ++mem) {
                    unsigned id = 0;
                    bool same = true;
                    for (unsigned r=w?24:0; same && r<=(w?31u:23u); r=r?r+1:16) {
                        for (unsigned k=mem?0:192; k<(mem?192u:256u); ++k) {
                            const uint64_t addr=t.modrm[k];
                            const uint32_t word=pre|uint32_t(addr)|(t.rex[r] & (addr >> 32));
                            const auto index=lookup<true>(t,root,word);
                            const auto &row=t.word_rows[index];
                            if (!index || (id && index!=id) ||
                                (row.control & (X86_CONTROL_SPECIAL|X86_CONTROL_SPECIAL_DETAIL)) ||
                                (word & row.check_mask)!=row.check_value) {
                                same=false;
                                break;
                            }
                            id=index;
                        }
                    }
                    if (same && id) {
                        rows[g*1024 + w*512 + mem*256 + i] = id;
                        ++accepted;
                    }
                }
            }
        }
    }
    fprintf(stderr, "verified prefix leaves: %zu/%zu\\n",accepted,rows.size());
    out.integers("uint16_t", "prefix_rows", rows);
}

'''+s[a:]
    return s.replace('vectorOutputs(b, X86_64_word_tables);','vectorOutputs(b, X86_64_word_tables);\n\tprefixRows(b, X86_64_word_tables);')

def extend_h(s,opts):
    a=s.index('/* Split an instruction with any prefixes')
    body='''WORD_INLINE const x86_word_row *
X86_FUNCTION(prefix_row)(const struct X86_TABLES *tables, const uint8_t *code,
                          x86_word_parts *parts, x86_word_encoding *encoding)
{
    const uint8_t lead = code[0];
    if (lead != 0x66 && (lead & 0xfe) != 0xf2)
        return NULL;
    const uint32_t g = lead == 0x66 ? 0 : 0xf4 - lead;
    const bool has_rex = (code[1] & 0xf0) == 0x40;
    const uint32_t rex = has_rex ? code[1] : 0;
    const uint32_t at = 2 + has_rex;
    if (code[at-1] != 0x0f)
        return NULL;
    const uint32_t op = code[at];
    const bool memory = code[at+1] < 192;
    const uint16_t row = x86_scan64.prefix_rows[g*1024 + (rex & 8)*64 + memory*256 + op];
    if (!row)
        return NULL;
    uint64_t bytes;
    memcpy(&bytes, code+at, sizeof(bytes));
    const uint32_t prefix = g ? g << X86_WORD_REPEAT : 1u << X86_WORD_OPSIZE;
    X86_FUNCTION(split)(tables,code,bytes,at,256+op,
        tables->rex[rex ? 16+(rex&15):0]|prefix,parts);
    encoding->prefix = g ? lead : 0x660000;
    encoding->opcode = 0x0f | op << 8;
    encoding->rex = rex;
    return tables->word_rows + row;
}

'''
    s=s[:a]+body+s[a:]
    i=s.index('			if (WORD_LIKELY(row))')
    s=s[:i]+'''			if (!row && X86_WIDE && (output == X86_DETAIL || OUTPUT_TEXT))
                row = X86_FUNCTION(prefix_row)(tables, at, &parts, &encoding);
'''.replace('OUTPUT_TEXT','1'if 'text'in opts else '0').replace(chr(10),' '+chr(92)+chr(10))+s[i:]
    return s

link('base')
x86 = src / 'arch/X86'
s = (x86 / 'X86WordDecode.h').read_text()
c = (x86 / 'X86WordDecoder.c').read_text()
g = src/'suite/synctools'
sp.run(['clang++-18','-std=c++17','-O2','-I'+str(g),'-I'+str(src/'include'),'-x','c++','-','-o',build/'gen'],
       input=extend_gen((g/'x86_word_scan.cpp').read_text()),text=True,check=True)
sp.run([build/'gen',build/'X86GenWordScan.inc'],check=True)
for name in ('control','prefix','prefixtext','outline','outlinetext','prefixmap','split'):
    h=s
    if name not in ['split','control']:
        (build/name).mkdir(exist_ok=True)
        shutil.copyfile(build/'X86GenWordScan.inc',build/name/'X86GenWordScan.inc')
        h=extend_h(s,name)
        if 'outline' in name:
            h=h.replace('WORD_INLINE const x86_word_row *\nX86_FUNCTION(prefix_row)', 'WORD_OUTLINE const x86_word_row *\nX86_FUNCTION(prefix_row)')
    if name in ['prefixmap','split']:
        h=h.replace('X86_DEFINE_NEXT(name, output, name, false, false)','X86_DEFINE_NEXT(name, output, name, false, X86_WIDE)')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',c,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()

def arms(name,copy=False,inline=True):
    objects=[]
    for f in ['AArch64Mapping.c','AArch64InstPrinter.c']:
        path='arch/AArch64/'+f
        data=(src/path).read_text()
        if inline:data='#define CAPSTONE_ARM_INLINE_ALIAS_DETAILS\n'+data
        if copy and f=='AArch64Mapping.c':
            data=data.replace('defined(CAPSTONE_AARCH64_FOUR_OUTPUT)) &&','1) &&')
        objects.append(compile_one(name,path,data))
    return objects
for name in ['inline','inlinecopy','copy']:
    objs=arms(name,'copy'in name, 'inline'in name)
    link(name,objs)
    if name=='inline':
        link('both',objs+[build/'prefix'/'X86WordDecoder.c.o'])
    if name=='inlinecopy':
        link('other',objs+[build/'outlinetext'/'X86WordDecoder.c.o'])
