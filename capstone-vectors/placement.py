"""Hold the non-x86 consumer's code and data positions across the 32-bit ID change."""
from pathlib import Path
import hashlib,json,platform,shutil,subprocess as sp
from writer_layout import capture
def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    host=platform.machine();old=json.loads((r/'expected.json').read_bytes())[host];meta=json.loads((r/'once.json').read_bytes())
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    def run(*args):return sp.check_output(args,text=True).strip()
    def link(stage):
        out=w/('foreign-'+stage)
        run('clang++','-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',lib,*flags,'-o',out)
        shutil.copyfile(out,w/('foreign-'+stage+'-copy'))
        return capture(out)
    natural={'base':link('base')}
    assert natural['base']==old['base']
    patch=r/'once.patch';assert sha(patch)==meta['sha256']
    run('git','-C',src,'apply','--index',patch)
    assert run('git','-C',src,'write-tree')==meta['tree']
    def buildlib():run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    buildlib();natural['once']=link('once');assert natural['once']==old['once']
    a,b=natural['base'],natural['once'];function='cs_disasm_iter'
    delta=a['functions'][function][0][1]-b['functions'][function][0][1]
    assert 0<delta<4096 and delta%4==0
    # Add only a diagnostic spacing block in a private x86-only function that
    # the five non-x86 iterators never enter. No such change is proposed for the library.
    source=src/'arch/X86/X86DisassemblerDecoder.c';text=source.read_text()
    start=text.index('bool X86_getInstructionScanResult(csh ud,')
    pos=text.index('\n{',start)+2
    units=delta//4 if host=='aarch64' else delta
    def control(trap):
        if trap:
            # The same-sized witness terminates if any given fixture enters the x86 function.
            inst='brk #0' if host=='aarch64' else 'int3'
        else:inst='nop'
        body=f'\n\t__asm__ volatile (".rept {units}\\n\\t{inst}\\n\\t.endr");'
        source.write_text(text[:pos]+body+text[pos:])
        buildlib();return link('witness' if trap else 'matched')
    matched=control(False);witness=control(True)
    natural['matched']=matched
    coords=lambda l:{sec:vs[:2] for sec,vs in l['sections'].items()}
    fs=lambda l:{n:[[x[0],x[1],x[2]] for x in vs] for n,vs in l['functions'].items()}
    proof=dict(delta=delta,units=units,baseline=meta['parent'],source=meta,host=host,layouts=natural,witness=witness,
               same_functions=fs(matched)==fs(a),same_sections=coords(matched)==coords(a),same_witness=fs(matched)==fs(witness) and coords(matched)==coords(witness))
    save('placement',proof)
    assert proof['same_witness'] and matched['functions'][function][0][1]==a['functions'][function][0][1],proof
    from foreign_program import compare
    compare(r,w,save)
    save('complete',dict(complete=True,host=host,stages=list(natural),source=meta,delta=delta,same_functions=proof['same_functions'],same_sections=proof['same_sections']))

