from bisect import bisect_right
from collections import Counter
from pathlib import Path
import math
import os
import subprocess as sp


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


def attribute(root, work, selected, iced, save):
    tracer = work / "sample-ip.so"
    sp.run(["clang", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC", "-std=c11", "-O2",
            root / "profile-ip.c", "-o", tracer], check=True)
    exe = {"base": (work / "intel-base", "private"),
           "entry": (work / "intel-entry", "private"),
           "fast": (iced, "fast")}
    positions = {k: image_symbols(f) for k, (f, _) in exe.items()}
    rows = {}
    for name, (input_bin, intervals, bits) in selected.items():
        for mode in (1, 2):
            stats = {}
            reference, engine = exe["base"]
            baseline = sp.check_output([reference, engine, str(mode), "10", input_bin, intervals, bits], text=True)
            runtime = int(baseline.split()[0])
            assert runtime > 100_000
            repeats = math.ceil(12_000_000_000 / runtime)
            for label, (target, engine) in exe.items():
                start, symbols = positions[label]
                cmd = lambda n: [target, engine, str(mode), str(n), input_bin, intervals, bits]
                record = work / "sampled-program-counters"
                result = list(map(int, sp.check_output(cmd(repeats), text=True, env=dict(
                    os.environ, LD_PRELOAD=str(tracer), CS_PROFILE_OUT=str(record))).split()))
                samples = Counter()
                offsets = Counter()
                for addr in record.read_text().splitlines():
                    pc = int(addr, 16)
                    i = bisect_right(start, pc) - 1
                    if i >= 0 and pc < start[i] + symbols[start[i]][0]:
                        name_at_pc = symbols[start[i]][1]
                        samples[name_at_pc] += 1
                        offsets[(name_at_pc, hex(pc - start[i]))] += 1
                    else:
                        samples["outside_executable"] += 1
                record.unlink()
                count = sum(samples.values())
                assert count >= 250, (name, label, mode, count, result[0])
                stats[label] = dict(samples=count, bins=samples.most_common(45),
                                    hottest=[(name, offset, n) for (name, offset), n in offsets.most_common(35)],
                                    record=result[2:], cpu_ns_under_sampling=result[0])
            assert stats["base"]["record"] == stats["entry"]["record"], (name, mode, stats)
            assert stats["fast"]["record"][:3] == stats["entry"]["record"][:3], (name, mode, stats)
            rows[f"{name}/{mode}"] = stats
            save("pc-profile", rows)
