from bisect import bisect_right
from collections import Counter, defaultdict
from functools import cache
from pathlib import Path
import subprocess

from elftools.dwarf.callframe import FDE
from elftools.elf.elffile import ELFFile


@cache
def frame_ranges(path):
    """Use unwind ranges to recognize resolved libc entry points."""
    with Path(path).open("rb") as image:
        elf = ELFFile(image)
        return {
            entry["initial_location"]: entry["address_range"]
            for entry in elf.get_dwarf_info().EH_CFI_entries()
            if isinstance(entry, FDE)
        }


def containing_map(segments, address):
    return next((part for part in segments if part[1] <= address < part[2]), None)


def parse_snapshot(path):
    segments, routines, samples = [], {}, []
    for row in path.read_text().splitlines():
        kind, *parts = row.split("\t")
        if kind == "M":
            base, start, end = (int(field, 16) for field in parts[:3])
            segments.append((base, start, end, parts[3]))
        elif kind == "S":
            routines[parts[0]] = int(parts[1], 16)
        elif kind == "P":
            samples.append(tuple(int(field, 16) for field in parts))
        else:
            raise ValueError(row)
    return segments, routines, samples


def previous_call(stream, segments, address):
    """Accept direct calls and the PLT-free RIP-relative call form."""
    for start, limit, file_offset in segments:
        if start <= address - 6 and address <= limit:
            stream.seek(file_offset + address - 6 - start)
            data = stream.read(6)
            if data[1] == 0xe8:
                return address - 5
            if data[:2] == bytes((0xff, 0x15)):
                return address - 6
    return None


def decode_snapshot(path, executable, code_positions, code_symbols):
    segments, routines, samples = parse_snapshot(path)
    assert any(not part[3] for part in segments) and samples
    regions = defaultdict(list)
    resolved = []
    for name, address in routines.items():
        segment = containing_map(segments, address)
        if segment is None or not segment[3] or not Path(segment[3]).is_file():
            continue
        base, _, segment_end, library = segment
        length = frame_ranges(library).get(address - base, 0)
        if 0 < length <= segment_end - address:
            regions[address, address + length].append(name)
            resolved.append(name)


    counts, callers, libraries, addresses = Counter(), Counter(), Counter(), {}
    with executable.open("rb") as stream:
        elf = ELFFile(stream)
        code_segments = [(part["p_vaddr"], part["p_vaddr"] + part["p_filesz"], part["p_offset"])
                         for part in elf.iter_segments()
                         if part["p_type"] == "PT_LOAD" and part["p_flags"] & 1]
        for pc, caller in samples:
            segment = containing_map(segments, pc)
            if segment is None or segment[3]:
                libraries[Path(segment[3]).name if segment else "unmapped"] += 1
            name = next(("/".join(names) for (start, end), names in regions.items()
                         if start <= pc < end), None)
            if name is None:
                continue
            counts[name] += 1
            if not caller:
                continue
            if caller not in addresses:
                addresses[caller] = previous_call(stream, code_segments, caller)
            call = addresses[caller]
            if call is None:
                continue
            i = bisect_right(code_positions, call) - 1
            if i >= 0:
                start = code_positions[i]
                length, text_symbol = code_symbols[start]
                if start <= call < start + length:
                    callers[name, text_symbol, call] += 1
    start = routines.get('memset')
    span=[b-a for a,b in regions if a==start]
    mh=Counter(pc-start for pc,_ in samples if span and start<=pc<start+span[0])
    leading = callers.most_common(40)
    lines = subprocess.check_output(
        ["addr2line", "-e", executable, *(hex(call) for (_, _, call), _ in leading)], text=True
    ).splitlines() if leading else []
    return [pc for pc, _ in samples], {
        "total": len(samples),
        "fill_span": span, "fill_pc": mh.most_common(),
        "resolved_by_unwind_record": sorted(resolved),
        "modules": libraries.most_common(),
        "calls": counts.most_common(),
        "possible_callers": [(name, caller, count, source.rsplit("/", 1)[-1])
                             for ((name, caller, _), count), source in zip(leading, lines, strict=True)],
    }
