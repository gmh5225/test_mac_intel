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
            reps = max(1, round(seed["repeats"] * 0.68))
            rows = {k: [] for k in labels}
            results = {}
            for pair in range(10):
                j = (pair // 2) % len(labels)
                for k in (labels[j:] + labels[:j])[::1 if pair % 2 == 0 else -1]:
                    row = read(k, reps)
                    assert all(row[f] == seed[f] for f in ["ok", "bad", "bytes", "sum"]), (test, k)
                    rows[k].append(row)
            for k, rr in rows.items():
                t = [r["cpu_ns"] / (r["repeats"] * (r["ok"] + r["bad"])) for r in rr]
                if k == labels[0]:
                    base = t
                results[k] = "%+.2f/%d" % (100 * (median(t) / median(base) - 1), sum(x<y for x,y in zip(t,base)))
            with Path("evidence/paths.jsonl").open("a") as f:
                print(json.dumps([sample, mode, rows]), file=f)
            print(sample, mode, round(median(base), 3), results, flush=True)


bench("base control parent addrtailmodrm tight fixed lean reg tighttail fixedtail", "x32:putty-pe32:d x32:i386-bash:d x64:amd64-openblas:d x64:simd64-synthetic:d")
bench("base control parent merge early mergeearly late bzhi form", "x64:simd64-synthetic:s x64:amd64-openblas:s x64:amd64-bash:s x32:putty-pe32:s")
bench("base control fast mergefast fastlate fastbzhi dual single mergefastlate", "x64:simd64-synthetic:s x64:amd64-openblas:s x64:amd64-bash:s x32:putty-pe32:s")
bench("base control arm split nomap nomapsplitlocal", "a32:armel-bash:sd t32:armhf-bash:sd a64:arm64-bash:sfd ppc:ppc64el-bash:fd rv64:riscv64-bash:sfd")
