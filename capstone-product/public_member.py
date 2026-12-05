"""Redirect only the NeverD caller in the reference executable."""
import hashlib
import io
from pathlib import Path
import subprocess
import sys
from elftools.elf.elffile import ELFFile

def inspect(data):
    obj = ELFFile(io.BytesIO(data))
    symbols = obj.get_section_by_name('.symtab')
    undefined = {s.name for s in symbols.iter_symbols() if s['st_shndx'] == 'SHN_UNDEF'}
    text = {s.name: hashlib.sha256(s.data()).hexdigest()
            for s in obj.iter_sections() if s['sh_flags'] & 4}
    assert text
    return undefined, text

def main(archive, output):
    names = subprocess.check_output(['ar', 't', archive], text=True).splitlines()
    member, = [name for name in names if Path(name).name == 'Decoder.cpp.o']
    data = subprocess.check_output(['ar', 'p', archive, member])
    src = output.with_suffix('.input.o')
    src.write_bytes(data)
    old = 'X86_disasmIterText'
    new = 'neverd_probe_public_iter'
    try:
        subprocess.run(['objcopy', '--redefine-sym', old+'='+new, src, output], check=True)
        before, original = inspect(data)
        after, modified = inspect(output.read_bytes())
        assert old in before and new not in before and after == (before - {old}) | {new}
        assert original == modified
    finally:
        src.unlink()

if __name__ == '__main__':
    main(Path(sys.argv[1]), Path(sys.argv[2]))
