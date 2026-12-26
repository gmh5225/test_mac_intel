"""These experiments keep the ordinary callback route and use the pinned decoder throughout."""
from pathlib import Path
import re,subprocess as sp,shlex,shutil,platform,hashlib,json
build=Path('build')
src=Path('capstone-word')
e=Path('evidence')
cc=sp.check_output(['ninja','-C',build/'word','-t','commands','capstone_static'],text=True).splitlines()
def compileobj(n,path,edit):
    rel=src/path
    base=rel.read_bytes()
    s=base.decode()
    s=edit(s)
    w=build/n
    w.mkdir(exist_ok=True)
    cmd=next(shlex.split(t)for t in cc if t.endswith('/'+path))
    obj=w/(rel.name+'.o')
    try:
        rel.write_text(s)
        sp.run(cmd[:cmd.index('-MD')]+['-c',str(rel.resolve()),'-o',str(obj.resolve())],cwd=build/'word',check=True)
    finally:rel.write_bytes(base)
    return obj
def link(n,objects,ref='word'):
    root=build/'word';w=build/n;w.mkdir(exist_ok=True)
    lib=w/'libcapstone.a';lib0=root/'capstone/libcapstone.a'
    shutil.copyfile(lib0,lib)
    sp.run(['ar','rsD',lib,*objects],check=True)
    names=lambda l:sp.check_output(['ar','t',l])
    assert names(lib0)==names(lib)
    for o in objects:
        assert sp.check_output(['ar','p',lib,o.name])==o.read_bytes()
    for target,exe in [('world',build/('world-'+n)),('records',w/'records')]:
        c=shlex.split(sp.check_output(['ninja','-C',root,'-t','commands',target],text=True).splitlines()[-1])
        c=c[c.index('&&')+1:];c=c[:c.index('&&')]
        c[c.index('capstone/libcapstone.a')]=str(lib.resolve());c[c.index('-o')+1]=str(exe.resolve())
        sp.run(c,cwd=root,check=True)
    lib.unlink()
    if n=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    with (e/('rec-'+n+'.txt')).open('w')as f:
        for isa in ['armel','armhf','arm64','ppc64el','riscv64']:
            sp.run([w/'records',isa,'samples/'+isa+'-bash.text'],check=True,stdout=f)
    assert (e/('rec-'+n+'.txt')).read_bytes()==(e/'records-word.txt').read_bytes()
    (w/'records').unlink()
def change(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)
def initialize(s,n):
    stmt='if (constructed)\n\t\tMCInst_InitStorage(&mci, handle->arch, false);'
    loc=s.index(stmt)
    # Delegated decoder + printer + mapping and absence of post-printer were already checked.
    body=s[s.index('#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS\n\tuint16_t length = 4;',s.index('cs_decode_full_insn_body')):loc]
    assert 'const bool constructed = id != CS_MIXED_FULL_INIT;' in body
    prolog='''if (constructed) {
        memset(&mci, 0, offsetof(MCInst, Operands) + sizeof(mci.Operands[0]));
        /* flat_insn, address and csh are assigned immediately below. */
'''
    if n=='image':
        init='''        static const MCInst defaults = { .tied_op_idx = { TIES } };
        const size_t tail = offsetof(MCInst, x86opsize);
        memcpy((char *)&mci + tail, (const char *)&defaults + tail, sizeof(mci)-tail);
'''.replace('TIES',', '.join(['-1']*48))
        init+='        _Static_assert(MAX_MC_OPS == 48, "tie defaults");\n'
    elif n=='ranges':
        init='''        memset((char *)&mci + offsetof(MCInst, x86opsize), 0,
               offsetof(MCInst, tied_op_idx) - offsetof(MCInst, x86opsize));
        memset(mci.tied_op_idx, -1, sizeof(mci.tied_op_idx));
        memset((char *)&mci + offsetof(MCInst, ac_idx), 0, sizeof(mci)-offsetof(MCInst, ac_idx));
'''
    else:raise AssertionError(n)
    return change(s,stmt,prolog+init+'    }')
def printer(n,path,ed):
    return (n,[(path,ed)])
cs='cs.c';ap='arch/ARM/ARMInstPrinter.c';mp='arch/ARM/ARMMapping.c'
pp='arch/PowerPC/PPCInstPrinter.c';rv='arch/RISCV/RISCVInstPrinter.c'
def flag(name):return lambda s:'#undef '+name+'\n'+s
same=lambda s:s
def guard(s):
    # Only compare the legacy split scanner membership on details. Never skip the illegal reset.
    nextcs=Path('capstone-next/cs.c').read_text()
    k='MCInst mci;\n#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS\n'
    a=s.index(k,s.index('cs_decode_full_insn_body'))+len(k);b=s.index('#endif',a)
    old=nextcs.index(k,nextcs.index('cs_decode_full_insn_body'))+len(k)
    return s[:a]+'\textern bool MCInst_UsesConstructedOperands(const cs_struct *);\n'+nextcs[old:nextcs.index('#endif',old)]+s[b:]
def oldStorage(s):
    p=Path('capstone-next/MCInstStorage.c').read_text()
    a=p.index('CAPSTONE_INTERNAL bool MCInst_UsesConstructedOperands')
    return s+'\n#ifdef CAPSTONE_MIXED_NATIVE_OPERANDS\n'+p[a:]
def fold(s):
    patch=json.loads(Path('tools/arm-fold.json').read_text())
    path=src/'arch/ARM/ARMMapping.c'
    sp.run(['git','-C',src,'apply','--check','-'],input=patch,text=True,check=True)
    try:
        sp.run(['git','-C',src,'apply','-'],input=patch,text=True,check=True)
        return path.read_text()
    finally:path.write_text(s)
variants=[('control',[(cs,same),(ap,same),(pp,same),(rv,same)]),
          ('splitguard',[(cs,guard),('MCInstStorage.c',oldStorage)]),
          ('image',[(cs,lambda s:initialize(s,'image'))]),('ranges',[(cs,lambda s:initialize(s,'ranges'))]),
          printer('oldmarkup',ap,flag('CAPSTONE_INLINE_PRINTER_MARKUP')),printer('oldpp',pp,flag('CAPSTONE_PPC_MIXED_PRINT')),
          printer('oldrv',rv,lambda s:change(flag('RISCV_INLINE_REGISTER_CLASSES')(s),'#if defined(RISCV_INLINE_EXPANSION_COPY) && defined(__clang__)\n/* Expand', '#if 0\n/* Expand').replace('#if defined(RISCV_INLINE_EXPANSION_COPY) && defined(__clang__)\n#pragma clang attribute pop','#if 0\n#pragma clang attribute pop')),
          printer('armfold',mp,fold)]
for n,objects in variants:
    objs=[compileobj(n,p,edit)for p,edit in objects]
    link(n,objs)
    with (e/(n+'.sym')).open('w')as f:
        syms=sp.check_output(['nm','-nS',build/('world-'+n)],text=True)
        print('\n'.join(l for l in syms.splitlines() if any(t in l for t in ('cs_decode_full_insn','MCInst_MixedScan','MCInst_UsesConstructedOperands','_printer','PPC_map_detail','_nextParallel','_nextPredicated','ARM_printInst','PPC_printInst','RISCV_LLVM_printInstruction'))),file=f)
    for o in objs:o.unlink()
