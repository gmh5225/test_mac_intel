"""Change one existing branch displacement in a purpose-built ELF benchmark."""
import hashlib
import re
from struct import pack, unpack

from elftools.elf.elffile import ELFFile


def make_variants(original, publish):
    payload = original.read_bytes()
    with original.open("rb") as stream:
        elf = ELFFile(stream)
        assert elf.get_machine_arch() == "x64"
        symtab = elf.get_section_by_name(".symtab")

        def place(name):
            symbol, = symtab.get_symbol_by_name(name)
            section = elf.get_section(symbol["st_shndx"])
            rel = symbol["st_value"] - section["sh_addr"]
            assert section["sh_flags"] & 4 and section["sh_flags"] & 2
            assert rel + symbol["st_size"] <= section["sh_size"]
            return symbol["st_value"], section["sh_offset"] + rel, symbol["st_size"]

        iterator, offset, size = place("cs_disasm_iter")
        canonical, _, _ = place("cs_decode_full_insn")
        optimized, _, _ = place("X86_decodePublicTextProfile")
        reserve = {zone: place("cs_probe_text_" + zone) for zone in ("near", "late")}

    code = payload[offset:offset + size]
    pattern = bytes.fromhex("83 3f 04 4c 89 74 24 50 0f 85")
    matches = [m.start() for m in re.finditer(re.escape(pattern), code)]
    arch, = matches
    text = arch + 14
    branch = text + 7
    assert code[text:branch] == bytes.fromhex("80 bf aa 00 00 00 00")
    assert code[branch:branch + 2] == bytes.fromhex("0f 84")
    common = branch + 6 + unpack("<i", code[branch + 2:branch + 6])[0]
    assert common == text + unpack("<i", code[arch + 10:text])[0]
    setup_prefix = bytes.fromhex("49 89 ce 48 8b 01 49 89 42 10 49 89 f7 48 8b 1e 49 89 d4 4c 8b 0a")
    setup_suffix = bytes.fromhex("48 89 de 4c 89 ca 4c 89 d1 45 31 c9")
    call = common + len(setup_prefix) + 5 + len(setup_suffix)
    assert code[common:].startswith(setup_prefix + bytes.fromhex("4c 8d 44 24"))
    assert code[call - len(setup_suffix):call] == setup_suffix and code[call] == 0xe8
    resume = iterator + call + 5
    assert resume + unpack("<i", code[call + 1:call + 5])[0] == canonical
    assert code[call + 5:call + 10] == bytes.fromhex("84 c0 4c 89 f1")

    def sha(data):
        return hashlib.sha256(data).hexdigest()

    def jmp(address, target):
        return b"\xe9" + pack("<i", target - (address + 5))

    # Every variant maps two identical trampolines. A single displacement in
    # cs_disasm_iter selects the arm. The full and scan paths are unchanged.
    for route, destination in (("entry", optimized), ("control", canonical)):
        generic = bytearray(payload)
        for addr, file_offset, capacity in reserve.values():
            assert payload[file_offset:file_offset + capacity] == b"\x90" * capacity
            copied = code[common:call]
            if route == "entry":
                # rdi still holds the handle. Qualify mode and syntax before
                # executing the relocated iterator setup and otherwise enter
                # the original full record branch.
                a = b"\x83\x7f\x04\x08" # cmp dword [rdi + 4], CS_MODE_64
                b = b"\x83\x7f\x78\x04" # cmp dword [rdi + 0x78], CS_OPT_SYNTAX_INTEL
                origin = iterator + common
                selector = a + b"\x0f\x85" + pack("<i", origin - (addr + len(a) + 6))
                selector += b
                selector += b"\x0f\x85" + pack("<i", origin - (addr + len(selector) + 6))
                copied = selector + copied
            ret = addr + len(copied) + 5
            choice = copied + b"\xe8" + pack("<i", destination - ret) + jmp(ret, resume)
            assert len(choice) <= capacity
            generic[file_offset:file_offset + len(choice)] = choice
        for zone, (addr, _, _) in reserve.items():
            extended = generic.copy()
            displacement = pack("<i", addr - (iterator + branch + 6))
            extended[offset + branch + 2:offset + branch + 6] = displacement
            changed = [i for i, (a, b) in enumerate(zip(generic[offset:offset+size],
                                                      extended[offset:offset+size])) if a != b]
            assert changed and all(branch + 2 <= i < branch + 6 for i in changed)
            output = original.with_name(original.name.removesuffix("-base") + "-" + zone + "_" + route)
            output.write_bytes(extended)
            output.chmod(original.stat().st_mode)
            publish(output)
    return dict(iterator=iterator, size=size, sha256=sha(code), branch=branch, resume=resume,
                canonical=canonical, optimized=optimized,
                reserve={k: v[0] for k, v in reserve.items()},
                jumped_to=iterator + common, changed_range=[branch + 2, branch + 6])
