"""Produce and verify the one-section link-address diagnostic without objcopy."""
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from tempfile import TemporaryDirectory
from elftools.elf.elffile import ELFFile
import json, shutil, struct, subprocess as sp, sys


def append_text(source, delta=176):
    """Copy .text after the section table, updating only its offset and extent."""
    stream=ELFFile(BytesIO(source))
    assert stream.elfclass==64 and stream.little_endian
    i=stream.get_section_index('.text')
    text=stream.get_section(i)
    assert stream['e_type']=='ET_REL' and not stream.num_segments()
    data=text.data()
    offs=(len(source)+text['sh_addralign']-1)&-text['sh_addralign']
    h=stream['e_shoff']+i*stream['e_shentsize']
    assert stream['e_shentsize']==64 and h+64<=len(source) <=offs
    out=bytearray(source+b'\0'*(offs-len(source))+data+b'\xcc'*delta)
    struct.pack_into('<QQ',out,h+24,offs,len(data)+delta)
    emitted=ELFFile(BytesIO(out))
    for j,(old,new) in enumerate(zip(stream.iter_sections(),emitted.iter_sections(),strict=True)):
        if j==i:
            assert old.data()+b'\xcc'*delta==new.data()
        else:
            assert old.header == new.header and old.data() == new.data(), old.name
    return bytes(out),dict(real_text_sha256=sha256(data).hexdigest(),unchanged_bytes=len(data),
                         tail_delta=delta,unchanged_relocation_sections=sum(
                             s['sh_type'] in ('SHT_REL','SHT_RELA') for s in stream.iter_sections()))


def moved_archive(work,baseline):
    archive=work/'moved'/'libcapstone.a'
    archive.parent.mkdir()
    shutil.copyfile(baseline,archive)
    name='X86DisassemblerDecoder.c.o'
    member=work/name
    data=sp.check_output(['ar','p',baseline,name])
    shifted,receipt=append_text(data)
    member.write_bytes(shifted)
    sp.run(['ar','r',archive,member],check=True)
    assert sp.check_output(['ar','p',archive,name])==shifted
    member.unlink()
    return archive,receipt


if __name__=='__main__':
    cc='/opt/homebrew/opt/llvm@18/bin/clang'
    from subprocess import check_output, run
    with TemporaryDirectory() as temp:
        t=Path(temp)
        o,c=t/'source.o',t/'sample.c'
        c.write_text('extern int g(int); int f(int n) { return g(n) + 2; }\n')
        run([cc,'--target=x86_64-unknown-linux-gnu','-O2','-c',c,'-o',o],check=True)
        original=o.read_bytes(); shifted,proof=append_text(original)
        assert proof['unchanged_relocation_sections']>=2 and proof['unchanged_bytes']>0
        o.write_bytes(shifted)
        dump=check_output(['/opt/homebrew/opt/llvm@18/bin/llvm-readelf','-WSr',o],text=True)
        assert dump.count('R_X86_64_PLT32')==1 and 'g - 4' in dump, dump
    print(json.dumps(proof, indent=2))
