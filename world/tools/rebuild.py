"""Single-TU experiment; every contender uses identical options, object order and client."""
import json, subprocess as sp, os, re, shlex, shutil, hashlib, platform, sys
from pathlib import Path
e=Path('evidence');src=Path('capstone-word'); build=Path('build'); cm=build/'word'
spec=json.loads(Path('tools/probe.json').read_text())
commands=sp.check_output(['ninja','-C',cm,'-t','commands','capstone_static'],text=True).splitlines()
def run(*args,**kwargs):
    return sp.run(list(args),check=True,**kwargs)
def read(*args,**kwargs):
    return sp.check_output(list(args),**kwargs)
def cc(flags,path,obj):
    c=next(shlex.split(s) for s in commands if s.endswith('/'+path))
    run(*c[:c.index('-MD')],*flags,'-c',(src/path).resolve(),'-o',obj.resolve(),cwd=cm)
def link(n,objects,extra=()):
    w=build/n;lib=w/'libcapstone.a';lib0=cm/'capstone/libcapstone.a'
    shutil.copyfile(lib0,lib)
    run('ar','rsD',lib,*objects)
    assert read('ar','t',lib0)==read('ar','t',lib)
    for o in objects:assert read('ar','p',lib,o.name)==o.read_bytes()
    with (e/'tu-hashes.txt').open('a') as out:
        for o in objects:print(n,o.name,hashlib.sha256(o.read_bytes()).hexdigest(),file=out)
    for target,exe in [('world',build/('world-'+n)),('records',w/'records')]:
        c=shlex.split(read('ninja','-C',cm,'-t','commands',target,text=True).splitlines()[-1])
        c=c[c.index('&&')+1:];c=c[:c.index('&&')]
        c[c.index('capstone/libcapstone.a')]=str(lib.resolve());c[c.index('-o')+1]=str(exe.resolve())
        run(*c,*extra,cwd=cm)
    lib.unlink()
    if n=='ctrl':assert (build/'world-ctrl').read_bytes()==(build/'world-word').read_bytes()
def replay(n,record):
    with (e/('rec-'+n+'.txt')).open('w') as f:
        for isa,sample in spec['records']:
            run(record,isa,'samples/'+sample+'.text',stdout=f)
    rec=(e/('rec-'+n+'.txt')).read_bytes()
    assert len(rec.splitlines())==8*len(spec['records'])
    assert rec==(e/'rec-word.txt').read_bytes(),n
def syms(n):
    f=build/('world-'+n)
    syms=read('nm','-Sn',f,text=True)
    (e/(n+'.sym')).write_text('\n'.join(l for l in syms.splitlines() if re.search(r'cs_disasm_iter|_next|MCInst_MixedScan|cs_decode_full|^\w+ \w+ [tT] (?:PPC|ARM|AArch64|RISCV)|map_implicit_|map_groups|printOperand|printRegName',l)))
for n in ('word','next'):
    replay(n,build/n/'records');syms(n)
for n,v in spec['variants'].items():
    w=build/n;w.mkdir(exist_ok=False)
    for patch in v['patches']:
        run('git','-C',src,'apply','--check','-',input=patch.encode())
        run('git','-C',src,'apply','-',input=patch.encode())
    try:
        run('git','-C',src,'add','-u')
        if n!='ctrl':
            run('git','-C',src,'add','--','arch/RISCV/RISCVGenMappingCounts.inc','suite/synctools/riscv_mapping_counts.py')
            run('python3','-I',src/'suite/synctools/riscv_mapping_counts.py','--check')
        if n in ('bank','together'):
            run('git','-C',src,'add','--','arch/RISCV/RISCVGenGPRPrint.inc','suite/synctools/riscv_gpr_print.py')
            run('python3','-I',src/'suite/synctools/riscv_gpr_print.py','--check')
        tree=read('git','-C',src,'write-tree',text=True).strip()
        assert v['tree']==tree,(n,tree,v['tree'])
        with (e/'trees.txt').open('a') as fp:print(n,tree,file=fp)
        if v.get('generator'):
            gen=w/'gen'
            run('clang++-18','-O2','-std=c++17','-I'+str(src/'suite/synctools'),'-I'+str(src/'include'),src/'suite/synctools/x86_word_scan.cpp','-o',gen)
            run(gen,src/'arch/X86/X86GenWordScan.inc','--check');gen.unlink()
        objs=[]
        for path in v['files']:
            obj=w/(Path(path).name+'.o');cc([],path,obj);objs.append(obj)
            if path in spec['assembly']:
                asm=read('llvm-objdump-18','-dr','--no-show-raw-insn',obj,text=True)
                select=re.compile(spec['assembly'][path])
                (e/(n+'-'+obj.stem+'.asm')).write_text('\n\n'.join(x for x in asm.split('\n\n') if select.search(x.partition('\n')[0])))
        link(n,objs);syms(n);replay(n,w/'records')
        print('checked',n,flush=True)
        for obj in objs:obj.unlink()
        (w/'records').unlink()
    finally:
        run('git','-C',src,'restore','--staged','--','.')
        for patch in reversed(v['patches']):run('git','-C',src,'apply','-R','-',input=patch.encode())
    run('git','-C',src,'diff','--exit-code','--name-only')
