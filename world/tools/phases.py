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


import hashlib
spans = {
    "putty-amd64": (100259, "c000443a8b8924ed28e75eec48a68f7a77dbb09b41244c60313d4c84237d32ab"),
    "i386-crypto": (945418, "f5b92b7ce0365887e666b5c3ac5ddac42debcece34c43b2e5c00c602965f003f"),
    "amd64-crypto": (485572, "72487f4808cdad7824de40456d770f58429b91087aa8a06a4ea09f672b5eea8b"),
}


def common_span(name):
    start, expected = spans[name]
    data = Path(f"samples/{name}.text").read_bytes()
    if hashlib.sha256(data).hexdigest() != expected:
        raise RuntimeError(f"changed sample for {name} boundary comparison")
    span = name + "-common"
    suffix = data[start:]
    Path(f"samples/{span}.text").write_bytes(suffix)
    with Path("evidence/intervals.txt").open("a") as f:
        print(span, start, len(data), hashlib.sha256(suffix).hexdigest(), file=f)
    return span
common_span('amd64-crypto')
common_span('putty-amd64')

import platform
a=platform.machine()=='aarch64'
bench("word control reuse reusefrag reusejoin frag top reusetop reusetopfrag view swap" if a else "word control reuse frag reusefrag", "x64:amd64-crypto-common:d x64:amd64-openblas:d x64:putty-amd64-common:d x64:simd64-synthetic:d x32:putty-pe32:d")
if a:bench("word control addr addrcursor copy cursor addrflat root addrhalf addrpack tail", "x64:simd64-synthetic:s x64:amd64-openblas:s x64:putty-amd64-common:s x64:amd64-crypto-common:s x64:amd64-bash:s")
bench("word rebuild noscan off native early slot meta slotmeta skip slotalias", "a32:armel-bash:d t32:armhf-bash:d ppc:ppc64el-bash:d rv64:riscv64-bash:d a64:arm64-bash:d a32:armel-bash:f ppc:ppc64el-bash:f")
