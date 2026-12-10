from bisect import bisect_right
from collections import Counter
import math
import subprocess as sp

from profile_dso import parse_snapshot


def symbols(image):
    addresses = {}
    for line in sp.check_output(["nm", "-n", "-S", "--defined-only", image], text=True).splitlines():
        parts = line.split(maxsplit=3)
        if len(parts) == 4 and parts[2] in ("t", "T", "W", "w") and int(parts[1], 16):
            addresses[int(parts[0], 16)] = (int(parts[1], 16), parts[3])
    return sorted(addresses), addresses


def profile(root, work, fixed, files, save, host):
    tracer = work / "pc-sample.so"
    sp.run(["clang", "-Wall", "-Wextra", "-Werror", "-O2", "-shared",
            "-fPIC", root / "profile-ip.c", "-ldl", "-o", tracer], check=True)
    sample_path = work / "current.profile"
    rows = {}
    for name in ("ppc64el-ls", "ppc64el-cat", "riscv64-cp", "putty-32-0.85", "libmvec-amd64"):
        arch, data, start = files[name]
        for mode in ((0, 1) if arch in ("ppc64el", "amd64") else (0,)):
            observations = {}
            for tag in ("base", "control", "entry"):
                image = work / ("api-" + tag)
                points, entries = symbols(image)
                exe = fixed.select(tag)
                prefix = ["setarch", host, "-R", exe, arch, data, str(mode)]
                once = list(map(int, sp.check_output(
                    [*prefix, "1", str(start)], text=True).split()))
                repeats = max(1, math.ceil(1.8e9 / once[0]))
                measured = list(map(int, sp.check_output(
                    ["setarch", host, "-R", "/usr/bin/env",
                     f"LD_PRELOAD={tracer}", f"CS_PROFILE_OUT={sample_path}",
                     exe, arch, data, str(mode), str(repeats), str(start)],
                    text=True).split()))
                mappings, _, pcs = parse_snapshot(sample_path)
                sample_path.unlink()
                _, first, end, _ = next(row for row in mappings if not row[3])
                bins = Counter()
                offsets = Counter()
                for pc, _ in pcs:
                    i = bisect_right(points, pc) - 1
                    if pc < first or pc >= end or i < 0:
                        bins["outside executable"] += 1
                        continue
                    addr = points[i]
                    length, function = entries[addr]
                    if pc - addr >= length:
                        bins["other executable code"] += 1
                        continue
                    bins[function] += 1
                    offsets[function, pc - addr] += 1
                assert len(pcs) >= 1200, (name, mode, tag, len(pcs), measured)
                observations[tag] = dict(timing=measured[:2], samples=len(pcs), repeats=repeats,
                    bins=bins.most_common(40), offsets=[(*pc, n) for pc, n in offsets.most_common(80)],
                    control=once[2:])
            assert observations["base"]["control"] == observations["control"]["control"] == observations["entry"]["control"]
            rows[f"{name}/{mode}"] = observations
    for tag in ("base", "control", "entry"):
        image = work / ("api-" + tag)
        for name in ("cs_disasm_iter", "cs_decode_full_insn", "PPC_getInstruction"):
            out = sp.check_output(["objdump", "-d", "--no-show-raw-insn", "--disassemble=" + name,
                                   image], text=True)
            lines = out.splitlines()
            save("assembly-" + tag + "-" + name,
                 lines[:140] + (lines[-80:] if len(lines) > 220 else lines[140:]))
    save("attribution", rows)
