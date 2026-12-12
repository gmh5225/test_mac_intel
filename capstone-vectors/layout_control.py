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
        metadata=[(s.name,s['sh_type'],s.data()) for s in elf.iter_sections()
                  if isinstance(s,RelocationSection)]
    section=work/'padding-control.text'
    section.write_bytes(data + b'\xcc'*176)
    sp.run(['objcopy','--update-section','.text='+str(section),member],check=True)
    with member.open('rb') as f:
        elf=ELFFile(f); now=elf.get_section_by_name('.text')
        assert now.data() == section.read_bytes()
        now_metadata=[(s.name,s['sh_type'],s.data()) for s in elf.iter_sections()
                      if isinstance(s,RelocationSection)]
        assert metadata == now_metadata
        receipt=dict(real_text_sha256=sha256(data).hexdigest(), unchanged_bytes=len(data),
                     tail_delta=now['sh_size']-len(data),
                     unchanged_relocation_sections=len(metadata))
    sp.run(['ar','r',archive,member],check=True)
    member.unlink();section.unlink()
    return archive,receipt
