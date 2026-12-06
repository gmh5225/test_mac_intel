from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import io
import struct

def prepare(work: Path, save):
    wrapped = (work / "api-entry").read_bytes()
    image = ELFFile(io.BytesIO(wrapped))
    assert image["e_machine"] == "EM_X86_64"
    symbols = image.get_section_by_name(".symtab")
    def locate(name):
        symbol, = [s for s in symbols.get_symbol_by_name(name) if isinstance(s["st_shndx"], int)]
        return symbol

    public = locate("cs_disasm_iter")
    cold = locate("__wrap_X86_decodePublicFull")["st_value"]
    normal = locate("cs_decode_full_insn")["st_value"]
    section = image.get_section(public["st_shndx"])
    code_begin = public["st_value"]
    file_begin = section["sh_offset"] + code_begin - section["sh_addr"]
    size = public["st_size"]
    body = wrapped[file_begin:file_begin+size]
    call, = [i for i in range(size-4) if body[i] == 0xe8 and
             code_begin+i+5+struct.unpack_from("<i",body,i+1)[0] == cold]
    delta = normal-(code_begin+call+5)
    at = file_begin+call+1
    direct = wrapped[:at]+struct.pack("<i",delta)+wrapped[at+4:]
    assert len(direct)==len(wrapped) and direct!=wrapped
    for tag,data in (("base",wrapped),("entry",direct)):
        for suffix in ("","-copy"):
            p=work/("api-"+tag+suffix)
            p.write_bytes(data)
            p.chmod(0o755)
    save("direct-call-control",dict(address=code_begin+call,wrapper=cold,canonical=normal,length=len(wrapped),
                                    wrapped=hashlib.sha256(wrapped).hexdigest(),direct=hashlib.sha256(direct).hexdigest()))
    return ("base","entry")

