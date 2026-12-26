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
def ppc(a,n):
    if 'defaults' in n:
        i=a.index('PPC_get_detail(MI)->bc.bi = UINT8_MAX;')
        j=a.index('\n}',i)
        s='\n'.join(x.strip().replace('PPC_get_detail(MI)->bc.', '.').replace(';',',') for x in a[i:j].splitlines())
        a=a[:i]+'''static const ppc_bc defaults = {
    '''+s+'''
    };
    memcpy(&PPC_get_detail(MI)->bc,&defaults,sizeof(defaults));'''+a[j:]
    if 'writes' in n:
        a=a.replace('\n\t\tPPC_check_updates_cr0(MI);','\n\t\tif (get_detail(MI)->regs_write_count) PPC_check_updates_cr0(MI);')
    if 'empty' in n:
        i=a.index('const ppc_insn_form form = row->suppl_info.ppc.form;')
        j=a.index('PPC_get_detail(MI)->format = form;',i)
        a=a[:i]+'''const ppc_insn_form form = row->suppl_info.ppc.form;
    if ((get_detail(MI)->regs_write_count || ppc_is_b_form(form) || form==PPC_INSN_FORM_XLFORM_2) && detail_is_set(MI)){
        PPC_add_branch_predicates(MI,Bytes,BytesLen,form);
        PPC_check_updates_cr0(MI);
    }
    '''+a[j:]
    return a

def rows(a,n):
    if 'inline' in n or 'short' in n:
        a=a.replace('defined(PPC_MIXED_SHORT_METADATA) && !defined(CAPSTONE_DIET)', '(defined(PPC_MIXED_SHORT_METADATA) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)) && !defined(CAPSTONE_DIET)')
        a=a.replace('__attribute__((noinline, nouwtable, section(".cs_ppc_short_metadata_text")))','''#ifdef PPC_MIXED_SHORT_METADATA
__attribute__((noinline, nouwtable, section(".cs_ppc_short_metadata_text")))
#endif''')
        a=a.replace('#ifdef PPC_MIXED_SHORT_METADATA\n\t\tPPC_set_short_metadata(MI);','#if defined(PPC_MIXED_SHORT_METADATA) || defined(CAPSTONE_MIXED_NATIVE_OPERANDS)\n\t\tPPC_set_short_metadata(MI);')
        if 'inline' in n:
            a=a.replace('static void PPC_set_short_metadata(MCInst *MI)\n{\n\tcs_detail *detail = MI->flat_insn->detail;\n\tconst insn_map *row = &ppc_insns[MCInst_getOpcode(MI)];','static inline void PPC_set_short_metadata(MCInst *MI,const insn_map *row)\n{\n\tcs_detail *detail = MI->flat_insn->detail;').replace('PPC_set_short_metadata(MI);','PPC_set_short_metadata(MI,row);')
    if 'needed' in n:
        a=a.replace('map_implicit_reads(MI, ppc_insns);','if(row->regs_use[0]) map_implicit_reads(MI, ppc_insns);').replace('map_implicit_writes(MI, ppc_insns);','if(row->regs_mod[0]) map_implicit_writes(MI, ppc_insns);').replace('map_groups(MI, ppc_insns);','if(row->groups[0]) map_groups(MI, ppc_insns);')
    return ppc(a,n)

def ppcpaths(a,n):
    if n=='check':return a
    if n=='needed' or n=='neededwrites':return rows(a,n)
    if 'tiny' in n:
        b=a.index('/* Empty rows append nothing, including to a partially filled record.')
        e=a.index('const ppc_insn_form form',b)
        out='''#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS
    cs_detail *out = get_detail(MI);
'''
        if 'all' in n:
            out+='''    if (!(row->regs_use[2] | row->regs_mod[2] | row->groups[2] |
          out->regs_read_count | out->regs_write_count | out->groups_count)) {
'''
        for source,dest,func in [('regs_use','regs_read','map_implicit_reads'),('regs_mod','regs_write','map_implicit_writes'),('groups','groups','map_groups')]:
            out+=f'''    if (row->{source}[0]) {{
'''
            if 'all' not in n:
                out+=f'''        if (!out->{dest}_count && !row->{source}[2]) {{
'''
            out+=f'''            out->{dest}[0] = row->{source}[0];
            if (row->{source}[1])
                out->{dest}[1] = row->{source}[1];
            out->{dest}_count = 1 + (row->{source}[1] != 0);
'''
            if 'all' not in n:
                out+=f'''        }} else
            {func}(MI, ppc_insns);
'''
            out+='    }\n'
        if 'all' in n:
            out+='''    } else {
        map_implicit_reads(MI, ppc_insns);
        map_implicit_writes(MI, ppc_insns);
        map_groups(MI, ppc_insns);
    }
'''
        a=a[:b]+out+'#else\n    '+a[b:e]+'\n#endif\n    '+a[e:]
        return ppc(a,n)
    a=rows(a,'inline'+n)
    for source,dest in [('regs_use','regs_read'),('regs_mod','regs_write'),('groups','groups')]:
        old=f'memcpy(detail->{dest}, row->{source}, 2 * sizeof(row->{source}[0]));'
        assert old in a
        a=a.replace(old,f'''detail->{dest}[0] = row->{source}[0];
        if (row->{source}[1])
            detail->{dest}[1] = row->{source}[1];''')
    return a

actual=['check', 'needed', 'neededwrites', 'tiny', 'tinywrites', 'tinyall', 'tinyallwrites', 'exact', 'exactwrites', 'exactdefaults']

path='arch/PowerPC/PPCMapping.c'
a=(src/path).read_text()
def verify(name):
    root=build/'word'
    line=sp.check_output(['ninja','-C',root,'-t','commands','records'],text=True).splitlines()[-1]
    cmd=shlex.split(line)
    cmd=cmd[cmd.index('&&')+1:]
    cmd=cmd[:cmd.index('&&')]
    cmd[cmd.index('capstone/libcapstone.a')]=str(archive(name).resolve())
    exe=build/('record-'+name)
    cmd[cmd.index('-o')+1]=str(exe.resolve())
    sp.run(cmd,cwd=root,check=True)
    records=sp.check_output([exe,'ppc64el','samples/ppc64el-bash.text'],text=True)
    (asm/('ppc-'+name+'.txt')).write_text(records)
    expected=''.join(l for l in (asm/'records-word.txt').read_text().splitlines(keepends=True) if l.startswith('ppc64el '))
    assert len(expected.splitlines())==8 and records==expected
for n in actual:
    aa=ppcpaths(a,n)
    assert n=='check' or aa!=a
    obj=compile_one(n,path,aa)
    link(n,[obj])
    if n=='check':assert (build/'world-check').read_bytes()==(build/'world-word').read_bytes()
    verify(n)
    archive(n).unlink()
    snap(n,obj,['PPC_getInstruction','PPC_map_detail','PPC_init_cs_detail','PPC_set_instr_map_data','PPC_set_short_metadata'])
