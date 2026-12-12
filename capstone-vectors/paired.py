"""Sample both entry points from the same linked executable per dialect."""

from bisect import bisect_right
from collections import Counter
import math
import os
import random
from statistics import median
import subprocess as sp

from pc_profile import image_symbols, source_samples
from profile_dso import decode_snapshot


def attribute(root, work, selected, save):
    tracer = work / "sample-ip.so"
    sp.run(["clang", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC", "-std=c11", "-O2",
            root / "profile-ip.c", "-o", tracer], check=True)
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    executables = {tag: work / tag for tag in ("intel", "att")}
    positions = {tag: image_symbols(exe) for tag, exe in executables.items()}
    reports = {}
    for key, (input_file, intervals, bits) in selected.items():
        dialect, program = key.split("/", 1)
        exe = executables[dialect]
        start, symbols = positions[dialect]
        for mode in (1, 2, 3):
            counter = work / "sampled-program-counters"
            routing = ("capstone", "private")
            rng = random.Random(program + str(mode) + os.environ["RUNNER_NAME"])

            def run(route, n, sample=False):
                command = ["setarch", "x86_64", "-R"]
                if sample:
                    # Exec keeps ITIMER_PROF but resets the signal handler. Load
                    # it only in the final executable, with no timed wrapper.
                    command.extend(("env", "LD_PRELOAD=" + str(tracer), "CS_PROFILE_OUT=" + str(counter)))
                command.extend((exe, route, str(mode), str(n), input_file, intervals, bits))
                result = list(map(int, sp.check_output(command, text=True).split()))
                assert len(result) == 6 and result[0] > 0 and result[1] > 0
                return result

            warm = {route: run(route, 15) for route in routing}
            assert warm["capstone"][2:] == warm["private"][2:], (key, mode, warm)
            n = max(1, math.ceil(120_000_000 / min(row[0] for row in warm.values()))) * 15
            if n == 15:
                n *= 4
            timed = []
            for _ in range(8):
                round_order = rng.sample(routing, len(routing))
                rows = {route: run(route, n) for route in round_order}
                assert rows["capstone"][2:] == rows["private"][2:], (key, mode, rows)
                timed.append(rows)
            speedups = [rows["capstone"][0]/rows["private"][0] - 1 for rows in timed]
            repeat = {route: max(1, math.ceil(3_500_000_000 * n /
                      median(t[route][0] for t in timed))) for route in routing}
            profiles = {}
            for route in rng.sample(routing, len(routing)):
                result = run(route, repeat[route], sample=True)
                raw, dso = decode_snapshot(counter, exe, start, symbols)
                counter.unlink()
                bins, pcs = Counter(), {}
                for pc in raw:
                    ip = bisect_right(start, pc) - 1
                    if ip >= 0 and pc < start[ip] + symbols[start[ip]][0]:
                        symbol = symbols[start[ip]][1]
                        bins[symbol] += 1
                        if not symbol.startswith("_Z"):
                            pcs.setdefault(pc, Counter())[symbol] += 1
                    else:
                        bins["outside_executable"] += 1
                count = sum(bins.values())
                assert count >= 900 and warm[route][2] * repeat[route] == result[2] * 15
                profiles[route] = dict(samples=count, bins=bins.most_common(60),
                    source=source_samples(exe, pcs), dso=dso, timing=result,
                    repeats=repeat[route], ns_per_instruction=median(t[route][0] / t[route][2] for t in timed))
            reports[key + "/" + str(mode)] = dict(
                record=warm["capstone"][2:], speedup=median(speedups) * 100,
                timing=timed, profiles=profiles)
            save("paired", reports)
