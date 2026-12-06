from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import io
import struct

def prepare(w: Path, save):
    """Make matched timing images for scan workloads that never select AT&T."""
    image=(w/"api-entry").read_bytes()
    elf=ELFFile(io.BytesIO(image))
    assert elf["e_machine"]=="EM_X86_64"
    syms=elf.get_section_by_name(".symtab")

    def symbol(name):
        sym,=[s for s in syms.get_symbol_by_name(name) if isinstance(s["st_shndx"],int)]
        return sym

    iter_sym=symbol("cs_disasm_iter")
    text=elf.get_section(iter_sym["st_shndx"])
    start=iter_sym["st_value"]
    size=iter_sym["st_size"]
    off=text["sh_offset"]+start-text["sh_addr"]
    data=image[off:off+size]

    # cmpb $0, 0xad(%rdi) followed by the six-byte conditional branch.
    marker=bytes.fromhex("80 bf ad 00 00 00 00 0f 85")
    assert data.count(marker)==1
    index=data.index(marker)
    end=index+13
    branch=end+struct.unpack_from("<i",data,index+9)[0]
    assert end<branch<size

    def has_direct_call(at, name):
        address=symbol(name)["st_value"]
        return any(data[i]==0xe8 and start+i+5+struct.unpack_from("<i",data,i+1)[0]==address
                   for i in range(at,min(at+32,size-4)))

    assert has_direct_call(branch,"X86_decodeCachedATT32")
    assert has_direct_call(end,"cs_decode_full_insn")
    # In both controls the normal full decoder is selected. The first keeps
    # the conditional branch and removes the load, the second removes both.
    comparison=bytes.fromhex("0f 1f 44 00 00 39 ff")+data[index+7:end]
    nop=bytes.fromhex("0f 1f 80 00 00 00 00 66 0f 1f 44 00 00")
    assert len(comparison)==len(nop)==len(data[index:end])==13
    images={"base":image,"entry":image[:off+index]+nop+image[off+end:],
            "no-load":image[:off+index]+comparison+image[off+end:]}
    assert all(len(payload)==len(image) for payload in images.values())
    for name,payload in images.items():
        for suffix in ("","-copy"):
            dest=w/("api-"+name+suffix)
            dest.write_bytes(payload)
            dest.chmod(0o755)
    save("branch-control",dict(offset=off+index,virtual_address=start+index,length=end-index,
                               source=marker.hex(),images={k:hashlib.sha256(v).hexdigest() for k,v in images.items()}))
    return tuple(images)

