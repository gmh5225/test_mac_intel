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
patches=json.loads(Path('tools/choices31.json').read_text())
arm='arch/ARM/ARMInstPrinter.c'
mp='arch/ARM/ARMMapping.c'
x86='arch/X86/X86WordDecoder.c'
cs='cs.c'
pp='arch/PowerPC/PPCMapping.c';rv='arch/RISCV/RISCVMapping.c'
source={'ctrl':[pp,rv], 'mapped':[pp], 'predicate':[pp], 'both':[pp], 'dispatch':[rv]}
same=lambda s:s
def runpatch(x,rev=False):
    cmd=['git','-C',src,'apply']+(['-R'] if rev else [])
    sp.run(cmd+['--check','-'],input=x,text=True,check=True)
    sp.run(cmd+['-'],input=x,text=True,check=True)
def checks(n,samples):
    replay=build/n/'records'
    out=b''.join(sp.check_output([replay,isa,'samples/'+sample+'.text'])for isa,sample in samples)
    name='v3' if samples[0][0]=='x64' else 'sqlite'
    (e/(name+'-'+n+'.txt')).write_bytes(out)
    assert len(out.splitlines())==8*len(samples)
    if n!='ctrl':assert out==(e/(name+'-ctrl.txt')).read_bytes()
for n,objs in source.items():
    if n in ('compact','parallel','direct') and platform.machine()!='aarch64':continue
    pp=patches.get(n)
    if pp:
        # Applying overlapping staged diffs in one invocation is ambiguous.
        parts=[patches['armfold'],patches['armval']] if n=='foldval' else [patches['mapped'],patches['predicate']] if n=='both' else [pp]
    else:parts=[]
    for p in parts:runpatch(p)
    try:
        if n in ('parallel','compact'):
            cm=build/'word'
            gen=build/n/'generator'
            gen.parent.mkdir(exist_ok=True)
            sp.run(['clang++-18','-O2','-std=c++17','-I'+str(src/'suite/synctools'),'-I'+str(src/'include'),src/'suite/synctools/x86_word_scan.cpp','-o',gen],check=True)
            sp.run([gen,src/'arch/X86/X86GenWordScan.inc','--check'],check=True)
            gen.unlink()
        objects=[compileobj(n,path,same)for path in objs]
        link(n,objects)
        if n=='ctrl':assert (build/'world-ctrl').read_bytes()==(build/'world-word').read_bytes()
        samples=[(a,a+'-sqlite') for a in ['armel','armhf','ppc64el','riscv64']]
        if n in ('compact','parallel','direct','ctrl'):checks(n,[('x64','simd64-synthetic'),('x64','putty-amd64')])
        if n not in ('compact','parallel','direct'):checks(n,samples)
        (build/n/'records').unlink()
        for obj in objects:
            if n in ('compact','parallel','direct','ctrl') and obj.name=='X86WordDecoder.c.o':
                o=sp.check_output(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],text=True)
                (e/(n+'-scan.asm')).write_text('\n'.join(b for b in o.split('\n\n')if '<x64_nextParallel>:' in b or '<x64_nextPredicated>:' in b))
            obj.unlink()
    finally:
        for p in reversed(parts):runpatch(p,True)
    assert not sp.check_output(['git','-C',src,'diff','--name-only']).strip()
