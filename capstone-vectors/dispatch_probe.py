"""Isolate the two iterator admission branches in a controlled linked client."""

from hashlib import sha256
import re
import shutil
from struct import pack, unpack
import subprocess as sp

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

    # The branch itself runs only for x86 text. The cold stub inspects the
    # option-selected bit and executes a duplicate of the original call
    # setup. Each target returns to the same original cursor/update block.
    stub_source = """
      .text
      .globl probe
      probe:
        cmpb $2, 110(%rdi)
        jne 1f
        .byte 0xe9
        .long 0
      1:
        .byte 0xe9
        .long 0
      .section .note.GNU-stack,"",@progbits
    """
    scratch = path.with_name("checked-branch-template")
    sp.run(["clang", "-x", "assembler", "-c", "-o", scratch, "-"],
           input=stub_source.encode(), check=True)
    with scratch.open("rb") as stream:
        template = ELFFile(stream).get_section_by_name(".text").data()
    scratch.unlink()
    assert template[:7] == bytes.fromhex("80 7f 6e 02 75 05 e9")
    assert template[11] == 0xe9 and len(template) == 16
    back = entry + call + 5
    prefix = code[full_setup:call]
    jump = lambda start, dest: b"\xe9" + pack("<i", dest - start - 5)
    def call_setup(ip, callee):
        resume = ip + len(prefix) + 5
        return prefix + b"\xe8" + pack("<i", callee - resume) + jump(resume, back)

    # The 16-byte dispatch and both setup copies are identical in every image.
    # Only the inspected branch displacement chooses whether it is entered.
    first = route + len(template)
    fast_setup = call_setup(first, reader)
    second = first + len(fast_setup)
    slow_setup = call_setup(second, full)
    slow_gate = second + len(slow_setup)
    common = (template[:6] + jump(route+6, first) + jump(route+11, second) +
              fast_setup + slow_setup)
    assert slow_gate == route + len(common)
    common += jump(slow_gate, second)
    assert len(common) <= size_route and payload[r_offset:r_offset+size_route] == b"\x90" * size_route
    stable = bytearray(payload)
    stable[r_offset:r_offset+len(common)] = common
    proofs = {}
    for tag, target in (("base", entry + full_setup), ("route", route), ("control", slow_gate)):
        point = offset + branch + 2
        data = stable.copy()
        data[point:point+4] = pack("<i", target - (entry + branch + 6))
        if tag == "base":
            reference = data
        else:
            assert data[:point] == reference[:point] and data[point+4:] == reference[point+4:]
        output = path.with_name(name_prefix + tag)
        output.write_bytes(data)
        shutil.copymode(path, output)
        proofs[tag] = digest(data)
    return dict(binary=proofs, branch=entry+branch, fallback=entry+full_setup,
                iterator=entry, optimized=reader, trampoline=route,
                changed_bytes=[offset+branch+2, offset+branch+6],
                identical_foreign_branch=True, identical_inline_scan=True)
