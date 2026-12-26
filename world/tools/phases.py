"""Calibrated, reversed and rotated. No post-selection or trimming."""
from pathlib import Path
import json
from statistics import median
import subprocess as sp


def bench(labels, tests):
    labels = labels.split()
    for test in tests.split():
        arch, sample, modes = test.split(":")
        for m in modes:
            mode = dict(s="scan", f="format", d="detail")[m]

            def read(name, reps):
                return json.loads(sp.check_output(["build/world-" + name, "capstone", arch, mode,
                                  str(reps), "samples/" + sample + ".text"]))

            seed = read(labels[0], 0)
            reps = max(1, round(seed["repeats"] * 0.7))
            rows = {k: [] for k in labels}
            results = {}
            for pair in range(12):
                j = (pair // 2) % len(labels)
                for k in (labels[j:] + labels[:j])[::1 if pair % 2 == 0 else -1]:
                    row = read(k, reps)
                    assert all(row[f] == seed[f] for f in ["ok", "bad", "bytes", "sum"]), (test, k)
                    rows[k].append(row)
            for k, rr in rows.items():
                t = [r["cpu_ns"] / (r["repeats"]) for r in rr]
                if k == labels[0]:
                    base = t
                results[k] = "%+.2f/%d" % (100 * (median(x/y for x,y in zip(t,base)) - 1), sum(x<y for x,y in zip(t,base)))
            with Path("evidence/paths.jsonl").open("a") as f:
                print(json.dumps([sample, mode, rows]), file=f)
            print(sample, mode, round(median(base), 3), results, flush=True)
import platform
bench('word next check skip group fresh trio skiptrio skipsmall groupsmall','a32:armel-bash:dsf t32:armhf-bash:dsf')
if platform.machine()=='x86_64':
    bench('word next control noescape twoaddr pairplan','x32:putty-pe32:s x32:i386-bash:s x32:i386-avcodec:s x32:i386-crypto:s')
else:
    bench('word next control shift empty lane late shiftlane','x32:putty-pe32:df x32:i386-bash:df x32:i386-crypto:df x32:i386-avcodec:df')
    bench('word next control pred tail','x32:putty-pe32:s x32:i386-crypto:s x64:simd64-synthetic:s x64:amd64-openblas:s x64:amd64-crypto:s')
