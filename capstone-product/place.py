"""Relink an unchanged NeverD benchmark image with extra bytes at two ELF section ends."""
import hashlib,shlex,subprocess as sp
from pathlib import Path
from elftools.elf.elffile import ELFFile

def placed(build,t,binary,command,save):
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    sec={'.cs_x86_vector_fallback64_text': 336, '.cs_x86_vex_immediate_text': 50, '.cs_x86_vex_immediate_rodata': 1008}
    assembly=t/'ends.s';obj=t/'ends.o'
    assembly.write_text(''.join('.section '+k+(',"a"' if k.endswith('_rodata') else ',"ax"')+',@progbits\n.space '+str(n)+'\n' for k,n in sec.items())+'.section .note.GNU-stack,"",@progbits\n')
    command(['clang','-c',assembly,'-o',obj],'assemble-layout-control')
    line=sp.check_output(['ninja','-C',build,'-t','commands','capstone-product'],text=True).splitlines()[-1]
    args=shlex.split(line);pos=next(i for i,s in enumerate(args)if Path(s).name=='clang++');args=args[pos:]
    if '&&'in args:args=args[:args.index('&&')]
    out=args.index('-o')+1;assert(build/args[out]).resolve()==binary.resolve()
    original=t/'original.exe';args[out]=str(original);command(args,'unmodified-product-relink',build)
    assert sha(original)==sha(binary)
    target=t/'placed.exe';args[out]=str(target);command([*args,str(obj)],'placed-product-relink',build)
    def sections(f):
        with f.open('rb')as data:
            elf=ELFFile(data);return {s.name:[s['sh_addr'],s['sh_size']]for s in elf.iter_sections() if s['sh_flags']&2}
    old,new=sections(original),sections(target);assert all(new[k][1]-old[k][1]==n for k,n in sec.items()),(old,new)
    save('placement-inputs',dict(original=sha(original),checked=sha(binary),placed=sha(target),section_tail_bytes=sec,old=old,new=new))
    return target

