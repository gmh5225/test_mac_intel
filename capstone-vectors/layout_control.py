"""Recreate an observed ELF movement without changing any decoder instructions.

The test adds diagnostic bytes beyond the last symbol in the released decoder
object's .text. This is never a library patch or a ship candidate.
"""
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess as sp
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection


def relocations(elf):
    out={}
    for s in elf.iter_sections():
        if not isinstance(s,RelocationSection):
            continue
        symbols=elf.get_section(s['sh_link'])
        rows=[]
        for r in s.iter_relocations():
            sym=symbols.get_symbol(r['r_info_sym'])
            section=sym['st_shndx']
            idx=elf.get_section(section).name if isinstance(section,int) else section
            rows.append((r['r_offset'],r['r_info_type'],r.entry.get('r_addend'),
                         sym.name,idx,sym['st_value']))
        out[s.name]=rows
    return out

def moved_archive(work, baseline):
    archive = work/'moved'/'libcapstone.a'
    archive.parent.mkdir()
    shutil.copyfile(baseline, archive)
    name='X86DisassemblerDecoder.c.o'
    member=work/name
    member.write_bytes(sp.check_output(['ar','p',baseline,name]))
    with member.open('rb') as f:
        elf=ELFFile(f)
        text=elf.get_section_by_name('.text')
        syms=elf.get_section_by_name('.symtab')
        idx=elf.get_section_index('.text')
        assert all(s['st_value']+s['st_size']<=text['sh_size'] for s in syms.iter_symbols()
                   if s['st_shndx']==idx)
        data=text.data()
        metadata=relocations(elf)
    # GNU ld -r concatenates the sections and fixes their relocations.
    # objcopy --update-section discards .rela.text, so do not use it.
    tail_source=work/'padding-control.S'
    tail_source.write_text('.text\n.fill 176, 1, 0xcc\n.section .note.GNU-stack,"",@progbits\n')
    tail=work/'padding-control.o'
    linked=work/'merged.o'
    sp.run(['clang','-c',tail_source,'-o',tail],check=True)
    sp.run(['ld','-r',member,tail,'-o',linked],check=True)
    linked.replace(member)
    with member.open('rb') as f:
        elf=ELFFile(f); now=elf.get_section_by_name('.text')
        assert now.data() == data + b'\xcc'*176
        now_metadata=relocations(elf)
        assert metadata == now_metadata, [(k,len(v),len(now_metadata.get(k,()))) for k,v in metadata.items() if v!=now_metadata.get(k)]
        receipt=dict(real_text_sha256=sha256(data).hexdigest(), unchanged_bytes=len(data),
                     tail_delta=now['sh_size']-len(data),
                     unchanged_relocation_sections=len(metadata))
    sp.run(['ar','r',archive,member],check=True)
    member.unlink();tail_source.unlink();tail.unlink()
    return archive,receipt
