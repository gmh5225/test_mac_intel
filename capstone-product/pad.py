"""Append to an allocated ELF64 relocatable section without rebuilding its relocation or symbol tables."""
from pathlib import Path
from io import BytesIO
import hashlib,struct
from elftools.elf.elffile import ELFFile
def padded(src,dest,name,delta,tmp=None):
    assert delta>0 and name in ('.text','.rodata')
    raw=src.read_bytes();elf=ELFFile(BytesIO(raw));j=elf.get_section_index(name)
    assert elf.elfclass==64 and elf.little_endian and elf['e_type']=='ET_REL' and elf['e_machine']=='EM_X86_64' and elf['e_phnum']==0
    sec=elf.get_section(j);align=sec['sh_addralign'];size=sec['sh_size']
    assert align>0 and not align&(align-1) and sec['sh_type']=='SHT_PROGBITS' and sec['sh_flags']&2 and (name=='.text')==bool(sec['sh_flags']&4)
    # Section indices and section-relative offsets are stable. Redirect only the
    # target section's file offset and byte size to an extended, aligned copy.
    entry=elf['e_shoff']+j*elf['e_shentsize'];assert elf['e_shentsize']==64
    buf=bytearray(raw);start=(len(buf)+align-1)&-align
    assert struct.unpack_from('<QQ',raw,entry+24)==(sec['sh_offset'],size)
    buf.extend(bytes(start-len(buf)));buf.extend(sec.data());buf.extend((b'\x90' if name=='.text'else b'\0')*delta)
    struct.pack_into('<QQ',buf,entry+24,start,size+delta)
    dest.write_bytes(buf)
    new=ELFFile(BytesIO(dest.read_bytes()));assert new.num_sections()==elf.num_sections() and new.header==elf.header
    for i,(a,b)in enumerate(zip(elf.iter_sections(),new.iter_sections())):
        if i==j:
            assert all(a[k]==b[k]for k in a.header if k not in ('sh_size','sh_offset')) and b.data()[:size]==a.data() and b['sh_size']==size+delta
        else:
            assert a.header==b.header and a.data()==b.data(),(i,a.name)
    return hashlib.sha256(buf).hexdigest()

