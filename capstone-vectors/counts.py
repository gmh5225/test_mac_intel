"""Count fixed backend completions on real public records, then restore the scored archive."""
from pathlib import Path
import hashlib,json,shlex,subprocess as sp
def measure(r,w,src,build,lib,stage,cases,save,domain=False):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    def run(*a):return sp.check_output(a,text=True).strip()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    source=src/'arch/X86/X86Disassembler.c';original=source.read_text();archive=sha(lib);marker='// Public interface for the disassembler'
    assert original.count(marker)==1
    body=original.replace(marker,'unsigned long long probe_counts[4];\n'+marker)
    if stage!='base':
        target='MCInst_setOpcode(instr, '+('uid'if stage=='primary'else'record & X86_PRIMARY_UID_MASK')+');'
        assert body.count(target)==1
        field='0' if stage=='primary' else '(offset_size == 4 ? 2 : offset_size == 1 ? 1 : 0)'
        body=body.replace(target,target+'\n\textern unsigned long long probe_counts[4];\n\t++probe_counts['+field+'];')
    pos=body.index('cs_struct *handle = (cs_struct *)(uintptr_t)ud;',body.index(marker))+len('cs_struct *handle = (cs_struct *)(uintptr_t)ud;')
    body=body[:pos]+'\n\t++probe_counts[3];'+body[pos:]
    try:
        source.write_text(body);rebuild();exe=w/'public-backend-census'
        run('clang','-O2','-I',src/'include',r/'probe.c',lib,'-lm','-o',exe)
        records={k:list(map(int,run(exe,f,ix,bits,str(mode)).split()))for k,(mode,f,ix,bits)in cases.items()}
        assert len(records)==27 and all(sum(v[3:6])<=v[6] for v in records.values())
        save('mask-records-'+stage,{'records':records})
        if domain:
            so=w/('instrumented-mask-'+stage+'.so');run('clang','-shared','-fPIC','-I',src/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
            if stage!='base':
                checks=list(map(int,run(w/'mask-domain',w/'instrumented-mask-base.so',so).split()))
                assert checks[0]==3158016;save('mask-domain-'+stage,checks)
            spec=json.loads((r/'relative-rows.json').read_bytes())['full'];lines=[]
            for prop,name in [('uid','relative_uid'),('encoded','relative_width')]:
                lines.append('static const unsigned '+name+'[2][256] = {')
                for bits in ('32','64'):lines.append('{'+','.join(str(spec[bits].get(f'{op:02x}',{}).get(prop,0))for op in range(256))+'},')
                lines.append('};')
            (w/'relative-oracle.inc').write_text('\n'.join(lines)+'\n')
            command,=[z for z in json.loads((build/'compile_commands.json').read_bytes())if z['file'].endswith('/X86Disassembler.c')]
            flags=[s for s in shlex.split(command['command'])if s.startswith('-D')]
            run('clang','-O2','-std=gnu11',*flags,'-I',src,'-I',src/'include','-I',w,r/'relative-domain.c',lib,'-lm','-o',w/'raw-relative')
            checks=list(map(int,run(w/'raw-relative').split()));assert checks==[118784,167936];save('relative-raw-'+stage,checks)
    finally:
        source.write_text(original);assert run('git','-C',src,'hash-object',source)==run('git','-C',src,'rev-parse',':arch/X86/X86Disassembler.c')
        run('git','-C',src,'update-index','--refresh')
        rebuild();assert sha(lib)==archive
