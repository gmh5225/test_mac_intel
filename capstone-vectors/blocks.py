"""Isolate each first-fragment call against the production library and iced."""
from pathlib import Path
import hashlib, io, json, math, os, random, shlex, shutil, subprocess as sp
from elftools.elf.elffile import ELFFile

UNITS = {'X86DisassemblerDecoder.c', 'X86Disassembler.c', 'X86IntelInstPrinter.c'}
def digest(data):
    return hashlib.sha256(data).hexdigest()

def output(*args, **kw):
    return sp.check_output(args, **kw)

def run(*args, **kw):
    sp.run(args, check=True, **kw)

def layout(file):
    with file.open('rb') as stream:
        elf = ELFFile(stream)
        sections = {s.name: s['sh_size'] for s in elf.iter_sections() if s['sh_flags'] & 4}
        syms = elf.get_section_by_name('.symtab')
        targets = {s.name: s['st_size'] for s in syms.iter_symbols() if s.name in
                   ('X86_getInstruction','decodeInstructionFull','readOperands','printInstruction','X86_Intel_printInst','cs_decode_full_insn') or '.cold' in s.name}
    return dict(exec_bytes=sum(sections.values()),cold_bytes=sum(n for s,n in sections.items() if '.unlikely' in s or '.split.' in s),sections=sections,symbols=targets)

def prepare(r,w,build,base,stock,ice,flags,save):
    db=json.loads((build/'compile_commands.json').read_bytes())
    commands={}
    for entry in db:
        name=Path(entry['file']).name
        if name not in UNITS:continue
        args=shlex.split(entry['command'])
        obj=Path(entry['directory'])/args[args.index('-o')+1]
        if obj.is_file():
            assert name not in commands,entry
            commands[name]=(entry['directory'],args,obj)
    assert set(commands)==UNITS,commands.keys()
    members=output('ar','t',stock,text=True).splitlines()
    assert len(members)>=60 and len(members)==len(set(members))
    def contents(lib):
        return {m:digest(output('ar','p',lib,m)) for m in members}
    baseline=contents(stock); reports={};images={};profiles={}
    reference=w/'keep.c'
    reference.write_text('#include "arch/X86/X86ScanAdapter.h"\n__attribute__((used)) static __typeof__(&X86_disasmIterText) const keep = X86_disasmIterText;\n')
    run('clang','-O2','-I',base,'-I',base/'include','-c',reference,'-o',w/'keep.o')
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'foreign.cpp','-o',w/'foreign.o')
    def link_normal(tag,lib):
        run('clang++',w/'driver.o',lib,ice,*flags,'-o',w/('x86-'+tag))
        run('clang++',w/'foreign.o',w/'keep.o',lib,*flags,'-o',w/('foreign-'+tag))
        run('clang','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',w/(tag+'.so'))
        images[tag]={n:digest((w/(n+'-'+tag)).read_bytes()) for n in ('x86','foreign')}
        assert '__llvm_profile_write_file' not in output('nm', w/('x86-'+tag), text=True)
    archive_before=digest(stock.read_bytes())
    source=json.loads((r/'candidate.json').read_bytes())
    patch=r/'candidate.patch'
    assert digest(patch.read_bytes())==source['sha256']
    assert output('git','-C',base,'rev-parse','HEAD',text=True).strip()==source['parent']
    printer='X86IntelInstPrinter.c';name=printer+'.o'
    fixed=base/'arch/X86/X86GenAsmWriter1.inc'
    diagnostics={}
    def inspect(tag):
        cmd=json.loads((build/'compile_commands.json').read_bytes())
        entry,=[x for x in cmd if Path(x['file']).name==printer and Path(x['directory'],shlex.split(x['command'])[shlex.split(x['command']).index('-o')+1]).is_file()]
        args=shlex.split(entry['command']);obj=Path(entry['directory'])/args[args.index('-o')+1]
        assert digest(obj.read_bytes())==digest(output('ar','p',stock,name))
        timed=layout(obj)
        dest=w/('remarks-'+tag+'.o');args[args.index('-o')+1]=str(dest)
        proc=sp.run([*args,'-Rpass=inline'],cwd=entry['directory'],text=True,capture_output=True)
        if proc.returncode:raise RuntimeError(proc.stderr)
        def code(path):
            with path.open('rb')as stream:
                return {s.name:digest(s.data()) for s in ELFFile(stream).iter_sections() if s['sh_flags'] & 4}
        assert code(obj)==code(dest)
        rows=[line for line in proc.stderr.splitlines() if ": remark: 'printOperand' inlined into 'printInstruction'" in line]
        assert len(rows)=={'stock':0,'first':1,'second':1,'both':2}[tag],(tag,rows)
        if tag!='stock':
            assert all('always inline attribute at callsite' in line and 'X86GenAsmWriter1.inc:' in line for line in rows),rows
        diagnostics[tag]=dict(lines=rows,layout=timed,object=digest(obj.read_bytes()),matches=True)
        dest.unlink()
    inspect('stock');link_normal('stock',stock)
    assert digest((w/'runner').read_bytes())==images['stock']['x86']
    run('git','-C',base,'update-index','--refresh')
    run('git','-C',base,'apply','--index',patch)
    assert output('git','-C',base,'write-tree',text=True).strip()==source['tree']
    for f in ('x86_printer_dispatch','x86_mnemonic_sizes'):
        run('python3','-B',base/('suite/synctools/'+f+'.py'),'--check')
    both=fixed.read_text()
    for tag,keep in [('first',(0,)),('second',(1,)),('both',(0,1))]:
        text=both
        for op in (0,1):
            call='printOperand(MI, '+str(op)+', O);'
            assert text.count('X86_FIRST_OPERAND_CALL '+call)==1
            if op not in keep:text=text.replace('X86_FIRST_OPERAND_CALL '+call,call)
        fixed.write_text(text)
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        now=contents(stock);diff=[k for k in members if now[k]!=baseline[k]]
        assert diff==[name],(tag,diff)
        inspect(tag);link_normal(tag,stock)
    assert fixed.read_text()==both and len({v['object']for v in diagnostics.values()})==4
    save('inline-sites',dict(base_archive=archive_before,members=len(members),changed=[name],images=images,diagnostics=diagnostics,source=source))

    for route in ('public','fixed'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/('records-'+route+'.cpp'),'-ldl','-o',w/('records-'+route))
    from training import fetch
    foreign=fetch(r,w);assert len(foreign)==5
    save('foreign-corpus',foreign)
    return foreign

def measure(w,cases,foreign,save):
    recorded={};timed={}
    for name,(mode,code,extent,bits) in cases.items():
        if mode:continue
        proof={}
        for route in ('public','fixed'):
            for tag in ('first','second','both'):
                out=output(w/('records-'+route),w/'stock.so',w/(tag+'.so'),code,extent,bits,text=True)
                counts=[list(map(int,l.split())) for l in out.splitlines()]
                assert len(counts)==4 and all(x==counts[0] and x[1]>0 for x in counts)
                proof[route+'/'+tag]=counts
        recorded[name]=proof
    save('records',recorded)
    def clock(key,cmd,rival=None):
        names=[tag+copy for tag in ('stock','first','second','both') for copy in ('','+copy')]+([rival] if rival else [])
        def take(t,n):
            return list(map(int,output('setarch',os.uname().machine,'-R',*cmd(t.partition('+')[0],n)).split()))
        warm={t:take(t,1) for t in names}
        assert all(v[2:5]==warm['stock'][2:5] for v in warm.values())
        n=max(1,math.ceil(12e6/min(v[0] for v in warm.values())))
        checks={t:take(t,n)[2:] for t in names}
        assert all(z==checks['stock'] for t,z in checks.items() if t!=rival)
        order=names[:];rng=random.Random('first-fragment-inline/'+key);series=[]
        for _ in range(17):
            rng.shuffle(order);pair={}
            for t in order+order[::-1]:
                v=take(t,n);assert v[2:]==checks[t];both=pair.setdefault(t,[0,0]);both[0]+=v[0];both[1]+=v[1]
            series.append(pair)
        timed[key]=dict(n=n,checks=checks,blocks=series);save('timings',timed)
    for name,(mode,code,extent,bits) in cases.items():
        rival='fast' if mode else 'iced'
        for route in ('capstone','private'):
            clock(route+'/'+name,lambda t,n:[w/('x86-'+('stock' if t==rival else t)),t if t==rival else route,str(mode),str(n),code,extent,bits],rival)
    for z in foreign:
        for mode in range(3):
            clock('foreign/'+z['name']+'/'+str(mode),lambda t,n:[w/('foreign-'+t),z['arch'],w/(z['name']+'.text'),str(mode),str(n)])
    assert len(recorded)==6 and len(timed)==51
