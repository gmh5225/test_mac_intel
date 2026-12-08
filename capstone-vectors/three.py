from elftools.elf.elffile import ELFFile
import hashlib
import json
import re
from io import BytesIO
import subprocess as sp

from public_clients import link


def read_elf(path, link_map):
    payloads = {}
    with path.open("rb") as file:
        elf = ELFFile(file)
        for section in elf.iter_sections():
            flags = section["sh_flags"]
            if flags & 2 and section["sh_type"] != "SHT_NOBITS":
                payloads[section.name] = (section["sh_addr"], flags, section.data())
    owners = []
    for line in link_map.read_text().splitlines():
        match = re.match(r"^\s+(?:\.[^\s]+ +)?(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+(\S.*)$", line)
        if match:
            address, size = [int(match[n], 16) for n in (1, 2)]
            if size:
                owners.append((address, address + size, match[3]))
    return payloads, owners


def changed_ranges(before, after):
    assert len(before) == len(after)
    differences = [i for i, (a, b) in enumerate(zip(before, after)) if a != b]
    intervals = []
    for idx in differences:
        if intervals and intervals[-1][1] == idx:
            intervals[-1][1] = idx + 1
        else:
            intervals.append([idx, idx + 1])
    return intervals


def constant_references(path):
    with path.open("rb") as file:
        elf = ELFFile(file)
        target = elf.get_section_by_name(".rodata")
        assert target is not None
        start = target["sh_addr"] + 0x169f20
        symbols = elf.get_section_by_name(".symtab")
        funcs = [(s["st_value"], s["st_value"] + s["st_size"], s.name)
                 for s in symbols.iter_symbols() if s["st_info"]["type"] == "STT_FUNC" and s["st_size"]]
        edges = []
        for section in elf.iter_sections():
            if section["sh_type"] != "SHT_RELA":
                continue
            source = elf.get_section(section["sh_info"])
            if not source["sh_flags"] & 2:
                continue
            table = elf.get_section(section["sh_link"])
            for reloc in section.iter_relocations():
                symbol = table.get_symbol(reloc["r_info_sym"])
                kind = reloc["r_info_type"]
                p = reloc["r_offset"]
                if kind == 8:
                    address = reloc["r_addend"]
                else:
                    address = symbol["st_value"] + reloc["r_addend"]
                    if kind in (2, 4, 9, 24, 41, 42):
                        address += 4
                if not start <= address < start + 16:
                    continue
                use = [name for a,b,name in funcs if a <= p < b]
                raw = b"" if not source["sh_addr"] <= p < source["sh_addr"] + source["sh_size"] else (
                    source.data()[max(0, p - source["sh_addr"] - 6):p - source["sh_addr"] + 7])
                edges.append(dict(section=source.name, symbol=symbol.name, relocation=kind,
                                  target=address-start, from_address=p, functions=use,
                                  surrounding=raw.hex()))
        return dict(begin=start, bytes=target.data()[0x169f20:0x169f30].hex(), references=edges)


def matching_constants(archive, member, values):
    data = sp.check_output(["ar", "p", archive, member])
    elf = ELFFile(BytesIO(data))
    hits = []
    for s in elf.iter_sections():
        if not s.name.startswith(".rodata"):
            continue
        section = s.data()
        for value in values:
            prefix = bytes.fromhex(value)
            items = [m.start() for m in re.finditer(re.escape(prefix), section)]
            hits += [dict(section=s.name, flags=s["sh_flags"], byte_value=value, offsets=items)] if items else []
    return hits


def group(root, work, base, build, lib, flags, save):
    def run(*args):
        sp.run(args, check=True)

    spec = json.loads((root / "source.json").read_bytes())
    for dialect in ("att", "intel"):
        run("clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include",
            "-c", root / (dialect + "-driver.cpp"), "-o", work / (dialect + ".o"))
    roles = {}
    objects = {}
    references, input_constants = {}, {}
    variants = ["cccccccc66666666f3f3f3f3c5c5c5c5", "cc66f3c5" + "00" * 12]
    for role, node in spec.items():
        patch = root / (role + ".patch")
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
        assert sp.check_output(["git", "-C", base, "write-tree"], text=True).strip() == node["tree"]
        run("cmake", "--build", build, "--target", "capstone_static", "capstone_x86_printer_access", "--parallel", "4")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        extra = [helper, "-Wl,--wrap=X86_get_op_access", "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"),
                 "-Wl,--wrap=X86_option", "-Wl,--wrap=X86_postprinter", "-Wl,--wrap=X86_scanNativeBatch",
                 "-Wl,--wrap=X86_decodeRegisterFallback32", "-Wl,--wrap=X86_decodeATT32VectorMiss",
                 "-Wl,--emit-relocs"]
        link(root, work, base, lib, [*flags, *extra], role, save)
        for dialect in ("att", "intel"):
            exe = work / (dialect + "-" + role)
            run("clang++", work / (dialect + ".o"), lib, *flags, *extra,
                "-Wl,-Map=" + str(exe.with_suffix(".map")), "-o", exe)
        roles[role] = {n: read_elf(work / (n + "-" + role), work / (n + "-" + role + ".map"))
                       for n in ("api", "att", "intel")}
        references[role] = {route: constant_references(work / (route + "-" + role))
                            for route in ("att", "intel")}
        input_constants[role] = {member: matching_constants(lib, member, variants) for member in (
            "X86Vex32Output.c.o", "X86DisassemblerDecoder.c.o")}
        objects[role] = {}
        for name in sp.check_output(["ar", "t", lib], text=True).splitlines():
            data = sp.check_output(["ar", "p", lib, name])
            objects[role][name] = hashlib.sha256(data).hexdigest()

    assert objects["base"].keys() == objects["entry"].keys()
    changed = [n for n in objects["base"] if objects["base"][n] != objects["entry"][n]]
    assert changed == ["X86Vex32Output.c.o"], changed
    result = {}
    for dialect in ("api", "att", "intel"):
        (old, old_map), (new, new_map) = [roles[role][dialect] for role in ("base", "entry")]
        names = old.keys() | new.keys()
        changed_data = {}
        same_shape = {name: old[name][:2] == new[name][:2] and len(old[name][2]) == len(new[name][2])
                      for name in names if name in old and name in new}
        for name in sorted(names):
            if name not in old or name not in new:
                changed_data[name] = dict(present=[name in old, name in new])
                continue
            address, flags, left = old[name]
            after_address, after_flags, right = new[name]
            if same_shape[name] and left == right:
                continue
            node = dict(size=[len(left), len(right)], address=[address, after_address], flags=[flags, after_flags])
            if len(left) == len(right) and name != ".cs_x86_i386_text":
                ranges = changed_ranges(left, right)
                if len(ranges) <= 20:
                    node["ranges"] = [
                        dict(start=start, stop=stop, before=left[start:stop].hex(), after=right[start:stop].hex(),
                             owners=[sorted({src
                                             for low, high, src in match
                                             if low <= loc + start and loc + stop <= high})
                                     for loc, match in ((address, old_map), (after_address, new_map))])
                        for start, stop in ranges
                    ]
                else:
                    node["range_count"] = len(ranges)
            changed_data[name] = node
        result[dialect] = changed_data
    save("observed", dict(source=spec, changes=result, changed_objects=changed,
                          references=references, input_constants=input_constants))
    save("complete", dict(complete=True, source=spec))
