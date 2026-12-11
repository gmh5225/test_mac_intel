"""Sample the same ordinary path before and after the embedded-register lookup."""
from bisect import bisect_right
from collections import Counter
import math
import os
import subprocess as sp

from pc_profile import image_symbols, source_samples
from profile_dso import decode_snapshot


def attribute(root, work, selected, save):
    tracer = work / "sample-ip.so"
    sp.run(["clang", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC", "-O2",
            root / "profile-ip.c", "-o", tracer], check=True)
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    executables = {tag: work / (tag + "-standard") for tag in ("base", "entry")}
    positions = {tag: image_symbols(exe) for tag, exe in executables.items()}
    reports = {}
    input_file, intervals, bits = selected["libmvec-amd64"]
    active = work / "active-profile"
    for mode in (0, 1, 2):
        reports[str(mode)] = {}
        fingerprints = []
        for tag, target in executables.items():
            active.unlink(missing_ok=True)
            os.link(target, active)
            start, symbols = positions[tag]

            def command(n):
                return ["setarch", "x86_64", "-R", active, "capstone", str(mode),
                        str(n), input_file, intervals, bits]

            first = list(map(int, sp.check_output(command(10), text=True).split()))
            repeats = max(1, math.ceil(320_000_000_000 / first[0]))
            record = work / "sampled-program-counters"
            row = list(map(int, sp.check_output(command(repeats), text=True, env=dict(
                os.environ, LD_PRELOAD=str(tracer), CS_PROFILE_OUT=str(record))).split()))
            fingerprints.append(first[2:])
            raw, dso = decode_snapshot(record, active, start, symbols)
            record.unlink()
            bins, pcs = Counter(), {}
            for pc in raw:
                i = bisect_right(start, pc) - 1
                if i >= 0 and pc < start[i] + symbols[start[i]][0]:
                    symbol = symbols[start[i]][1]
                    bins[symbol] += 1
                    if not symbol.startswith("_Z"):
                        pcs.setdefault(pc, Counter())[symbol] += 1
                else:
                    bins["outside_executable"] += 1
            count = sum(bins.values())
            assert count >= 2400
            reports[str(mode)][tag] = dict(samples=count, bins=bins.most_common(60),
                source=source_samples(target, pcs), dso=dso, record=first[2:],
                ns_per_repetition=row[0]/repeats)
        assert fingerprints[0] == fingerprints[1]
    save("paired", reports)
