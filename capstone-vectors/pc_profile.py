from bisect import bisect_right
from collections import Counter
from pathlib import Path
import math
import os
import re
import subprocess as sp
from elftools.elf.elffile import ELFFile
from profile_dso import decode_snapshot


def image_symbols(exe):
    symbols = {}
    lines = sp.check_output(["nm", "-n", "-S", "--defined-only", exe], text=True)
    for line in lines.splitlines():
        fields = line.split(maxsplit=3)
        if len(fields) == 4 and fields[2] in "tTwW":
            pc, size = (int(value, 16) for value in fields[:2])
            if size:
                symbols.setdefault(pc, (size, fields[3]))
    point = sorted(symbols)
    return point, symbols


def loadable_code(exe):
    with exe.open("rb") as stream:
        elf = ELFFile(stream)
        relevant = {".rodata", ".data.rel.ro", ".got", ".got.plt"}
        return {section.name: (section["sh_addr"], section.data())
                for section in elf.iter_sections()
                if section["sh_flags"] & 4 or section.name in relevant}


def source_samples(exe, counts):
    if not counts:
        return []
    symbolized = sp.check_output(["addr2line", "-e", exe, "-a", "-f", "-i",
                                  *[hex(pc) for pc in counts]], text=True)
    source = Counter()
    current = None
    stack = []
    def flush():
        if current is not None and stack:
            source[tuple(stack)] += sum(counts[current].values())
    for line in symbolized.splitlines():
        if re.fullmatch(r"0x[0-9a-fA-F]+", line):
            flush()
            current = int(line, 16)
            stack = []
            continue
        match = re.search(r"([^/ ]+\.(?:c|h|inc|cpp)):(\d+)", line)
        if match:
            stack.append(match.group())
    flush()
    return source.most_common(160)


def attribute(root, work, selected, iced, save):
    tracer = work / "sample-ip.so"
    sp.run(["clang", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC", "-std=c11", "-O2",
            root / "profile-ip.c", "-o", tracer], check=True)
    exe = {"ordinary": (work / "base-standard", "capstone"),
           "bounded": (work / "base-standard", "private"),
           "fast": (iced, "fast")}
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    active = work / "active-profile"
    def select(target):
        active.unlink(missing_ok=True)
        os.link(target, active)
    positions = {k: image_symbols(f) for k, (f, _) in exe.items()}
    rows = {}
    dynamic_rows = {}
    for name, (input_bin, intervals, bits) in selected.items():
        for mode in ((1, 2) if name!="putty-32-0.85" else (1,)):
            stats = {}
            dynamic_stats = {}
            reference, engine = exe["ordinary"]
            select(reference)
            baseline = sp.check_output([active, engine, str(mode), "10", input_bin, intervals, bits], text=True)
            runtime = int(baseline.split()[0])
            assert runtime > 100_000
            repeats = math.ceil(88_000_000_000 / runtime)
            for label, (target, engine) in exe.items():
                start, symbols = positions[label]
                select(target)
                cmd = lambda n: [active, engine, str(mode), str(n), input_bin, intervals, bits]
                record = work / "sampled-program-counters"
                result = list(map(int, sp.check_output(cmd(repeats), text=True, env=dict(
                    os.environ, LD_PRELOAD=str(tracer), CS_PROFILE_OUT=str(record))).split()))
                samples = Counter()
                offsets = Counter()
                inside = {}
                raw_pcs, dynamic_stats[label] = decode_snapshot(record, active, start, symbols)
                for pc in raw_pcs:
                    i = bisect_right(start, pc) - 1
                    if i >= 0 and pc < start[i] + symbols[start[i]][0]:
                        name_at_pc = symbols[start[i]][1]
                        samples[name_at_pc] += 1
                        if label != "fast" and not name_at_pc.startswith("_Z"):
                            inside.setdefault(pc, Counter())[name_at_pc] += 1
                        offsets[(name_at_pc, hex(pc - start[i]))] += 1
                    else:
                        samples["outside_executable"] += 1
                record.unlink()
                count = sum(samples.values())
                assert count >= 1400, (name, label, mode, count, result[0])
                focused = {pc: counts for pc,counts in inside.items()
                           if any(name.startswith(("tryScalarOutput64","X86_disasmIterIntelPrepared64","__wrap_cs_disasm_iter","decodeIntel64RegisterMiss","X86_writeSimpleDetail","X86_writeVectorOutput","writePackedMemory","X86_scan","decodeInstruction","cs_disasm_iter","X86_getInstructionAfterExtensions","X86_disasmIter32","writeIntel32Vector","tryOutput32","decodeIntelMiss32","X86_disasmIterText","tryOutput64","X86_decodeOutputMiss64","X86_writeMemoryOutput","X86_Intel_printInst","X86_reg_access","X86_writeVectorOutput","X86_writeLegacyVectorOutput32","X86_writeVex32","X86_decodeOutputMiss32","X86_decodeRegisterFallback32","writeIntel32","X86_writePacked","printOperand")) for name in counts)}
                stats[label] = dict(samples=count, bins=samples.most_common(45),
                                    source=source_samples(target, inside),
                                    amd64=source_samples(target, focused),
                                    hottest=[(name, offset, n) for (name, offset), n in offsets.most_common(120)],
                                    record=result[2:], cpu_ns_under_sampling=result[0])
            assert stats["ordinary"]["record"] == stats["bounded"]["record"], (name, mode, stats)
            assert stats["fast"]["record"][:3] == stats["bounded"]["record"][:3], (name, mode, stats)
            rows[f"{name}/{mode}"] = stats
            save("pc-profile", rows)
            dynamic_rows[f"{name}/{mode}"] = dynamic_stats
            save("dso-profile", dynamic_rows)
