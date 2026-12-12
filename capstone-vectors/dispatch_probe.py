"""Isolate the two iterator admission branches in a controlled linked client."""

from hashlib import sha256
import re
import shutil
from struct import pack, unpack

from elftools.elf.elffile import ELFFile


def variants(path, name_prefix):
    payload = path.read_bytes()
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        assert elf.get_machine_arch() == "x64"
        table = elf.get_section_by_name(".symtab")

        def locate(name):
            symbol, = table.get_symbol_by_name(name)
            section = elf.get_section(symbol["st_shndx"])
            address = symbol["st_value"]
            rel = address - section["sh_addr"]
            size = symbol["st_size"]
            assert section["sh_flags"] & 4 and rel + size <= section["sh_size"]
            return address, section["sh_offset"] + rel, size

        entry, offset, size = locate("cs_disasm_iter")
        full, _, _ = locate("cs_decode_full_insn")
        reader, _, _ = locate("X86_decodePublicAMD64Intel")
        route, r_offset, size_route = locate("X86_probe_public_amd64_text")
        code = payload[offset:offset + size]
    digest = lambda binary: sha256(binary).hexdigest()

    def find(instruction):
        hit, = re.finditer(re.escape(instruction), code[:120])
        return hit.start()

    arch = find(bytes.fromhex("83 3f 04"))
    text = find(bytes.fromhex("80 bf aa 00 00 00 00"))
    assert arch < text
    branch = text + 7
    assert code[branch:branch+2] == b"\x0f\x84"
    assert code[arch+3:arch+8] == bytes.fromhex("4c 89 74 24 50")
    assert code[arch+8:arch+10] == b"\x0f\x85"
    full_setup = text + unpack("<i", code[arch+10:text])[0]
    assert full_setup == branch + 6 + unpack("<i", code[branch+2:branch+6])[0]
    setup_start = bytes.fromhex("49 89 ce 48 8b 01 49 89 42 10 49 89 f7 48 8b 1e 49 89 d4 4c 8b 0a")
    setup_suffix = bytes.fromhex("48 89 de 4c 89 ca 4c 89 d1 45 31 c9")
    assert code[full_setup:].startswith(setup_start + bytes.fromhex("4c 8d 44 24"))
    call = full_setup + len(setup_start) + 5 + len(setup_suffix)
    assert code[call-len(setup_suffix):call] == setup_suffix and code[call] == 0xe8
    assert entry + call + 5 + unpack("<i", code[call+1:call+5])[0] == full
    assert size_route >= 64

    back = entry + call + 5
    prefix = code[full_setup:call]
    jump = lambda start, dest: b"\xe9" + pack("<i", dest - start - 5)
    def call_setup(ip, callee):
        resume = ip + len(prefix) + 5
        return prefix + b"\xe8" + pack("<i", callee - resume) + jump(resume, back)

    # Cached states are generic=0, scan=1, Intel64=2. One comparison
    # feeds both conditional branches. Neither modifies flags, and only
    # the compile-time 7-byte no-text check is replaced with NOPs.
    fast_setup = call_setup(route, reader)
    control = route + len(fast_setup)
    common = fast_setup + call_setup(control, full)
    assert len(common) <= size_route and payload[r_offset:r_offset+size_route] == b"\x90" * size_route
    stable = bytearray(payload)
    stable[r_offset:r_offset+len(common)] = common
    branch_offset = offset + branch
    arch_offset = offset + arch
    proofs = {}
    for tag, target in (("base", None), ("route", route), ("control", control)):
        data = stable.copy()
        if target is not None:
            # Take one byte from the old seven-byte no-text comparison.
            # Both the spill and the remaining NOPs preserve cmp flags.
            spill = code[arch+3:arch+8]
            assert spill == bytes.fromhex("4c 89 74 24 50")
            below = b"\x0f\x82" + pack("<i", full_setup - text - 1)
            prefix = bytes.fromhex("80 7f 6e 01") + spill + below
            assert len(prefix) == text + 1 - arch
            data[arch_offset:offset+text+1] = prefix
            data[offset+text+1:branch_offset] = bytes.fromhex("66 0f 1f 44 00 00")
            data[branch_offset:branch_offset+6] = b"\x0f\x87" + pack("<i", target - (entry + branch + 6))
            assert data[:arch_offset] == stable[:arch_offset] and data[branch_offset+6:] == stable[branch_offset+6:]
        output = path.with_name(name_prefix + tag)
        output.write_bytes(data)
        shutil.copymode(path, output)
        proofs[tag] = digest(data)
    return dict(binary=proofs, branch=entry+branch, fallback=entry+full_setup,
                iterator=entry, optimized=reader, trampoline=route,
                changed_bytes=[arch_offset, branch_offset+6],
                same_foreign_destination=True, identical_inline_scan=True)
