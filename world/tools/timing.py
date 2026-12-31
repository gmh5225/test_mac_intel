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
bench('next ctrl txpad258 txlimit258 txpair258 txlength258 txcopies258 txsplit258 txspan258 txmem258 txop258 txhead258 txvector258 txwide258 txfast258 txwhole258 txcross258','a64:arm64-bash:fd a64:arm64-sqlite:fd')
bench('next ctrl txpad258 txlimit258 txpair258 txlength258 txcopies258 txsplit258 txspan258 txmem258 txop258 txhead258 txvector258 txwide258 txfast258 txwhole258 txcross258','ppc:ppc64el-bash:fd ppc:ppc64el-sqlite:fd')
bench('next ctrl txpad258 txlimit258 txpair258 txlength258 txcopies258 txsplit258 txspan258 txmem258 txop258 txhead258 txvector258 txwide258 txfast258 txwhole258 txcross258','a32:armel-bash:fd t32:armhf-bash:fd rv64:riscv64-bash:fd')
