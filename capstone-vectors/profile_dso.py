from bisect import bisect_right
from collections import Counter, defaultdict
from functools import cache
from pathlib import Path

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


def decode_snapshot(path, code_positions, code_symbols):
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

    counts, callers, libraries = Counter(), Counter(), Counter()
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
        i = bisect_right(code_positions, caller - 1) - 1
        if i >= 0:
            start = code_positions[i]
            length, text_symbol = code_symbols[start]
            if start <= caller - 1 < start + length:
                callers[name, text_symbol] += 1
    return [pc for pc, _ in samples], {
        "total": len(samples),
        "resolved_by_unwind_record": sorted(resolved),
        "modules": libraries.most_common(),
        "calls": counts.most_common(),
        "possible_callers": [(name, caller, count)
                             for (name, caller), count in callers.most_common(40)],
    }
