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
            reps = max(1, round(seed["repeats"] * 0.9))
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
bench('next ctrl vxdualvex prtag linraw linpair linbranch linshift linaddress linoffset linpairfield linpairpacked linrawpair linrawshift linrawbranch linrawaddress linrawoffset linrawpairfield linrawpairpacked','x32:putty-pe32:df x32:i386-bash:df x32:i386-avcodec:d x32:i386-crypto:d x32:scalar32:d')
bench('next ctrl vxdualvex prtag linraw linpair linbranch linshift linaddress linoffset linpairfield linpairpacked linrawpair linrawshift linrawbranch linrawaddress linrawoffset linrawpairfield linrawpairpacked','x64:putty-amd64:df x64:amd64-bash:df x64:amd64-avcodec:d x64:amd64-openblas:df x64:amd64-crypto:df x64:simd64-synthetic:df x64:scalar64:d')
