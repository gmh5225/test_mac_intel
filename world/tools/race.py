#!/usr/bin/env python3
"""Interleaved race between decoders on one host.

usage: race.py --world BIN --arch A --libs a,b --modes m,n --files f,g [--rounds N]

Every round runs each library once per (file, mode) in a random order. The
table reports the best and the median nanoseconds of CPU per instruction.
"""
import argparse, json, random, statistics, subprocess, sys, pathlib

p = argparse.ArgumentParser()
p.add_argument("--world", required=True, help="name=path[,name=path...] of client binaries")
p.add_argument("--arch", required=True)
p.add_argument("--libs", required=True, help="lib or client:lib")
p.add_argument("--modes", default="scan,operands,format,detail")
p.add_argument("--files", required=True)
p.add_argument("--rounds", type=int, default=7)
p.add_argument("--json")
a = p.parse_args()
worlds = dict(x.split("=", 1) if "=" in x else ("w", x) for x in a.world.split(","))
first = next(iter(worlds))
libs = [(x.split(":", 1) if ":" in x else (first, x)) for x in a.libs.split(",")]
rows = {}
reps = {}


def go(w, lib, mode, f, n):
    r = subprocess.run([worlds[w], lib, a.arch, mode, str(n), f], capture_output=True, text=True)
    if r.returncode:
        return None
    return json.loads(r.stdout)


keys = [(w, l, m, f) for f in a.files.split(",") for m in a.modes.split(",") for w, l in libs]
for k in keys:
    r = go(k[0], k[1], k[2], k[3], 0)
    if r:
        reps[k] = r["repeats"]
        rows[k] = dict(meta={x: r[x] for x in ("ok", "bad", "bytes")}, ns=[r["ns_per_insn"]], mb=[r["mb_s"]])
for i in range(a.rounds):
    order = [k for k in keys if k in reps]
    random.shuffle(order)
    for k in order:
        r = go(k[0], k[1], k[2], k[3], reps[k])
        rows[k]["ns"].append(r["ns_per_insn"])
        rows[k]["mb"].append(r["mb_s"])
for f in a.files.split(","):
    for m in a.modes.split(","):
        print(f"== {pathlib.Path(f).stem} {a.arch} {m}")
        base = None
        for w, l in libs:
            k = (w, l, m, f)
            if k not in rows:
                continue
            q = rows[k]
            best, med = min(q["ns"]), statistics.median(q["ns"])
            if base is None:
                base = (best, med)
            name = l if len(worlds) == 1 else f"{w}:{l}"
            print(f"  {name:22s} best {best:7.2f} med {med:7.2f} ns/insn  {max(q['mb']):8.1f} MB/s"
                  f"  x{best / base[0]:.2f}  ok {q['meta']['ok']} bad {q['meta']['bad']}")
if a.json:
    pathlib.Path(a.json).write_text(json.dumps([dict(client=k[0], lib=k[1], mode=k[2], file=k[3], **v) for k, v in rows.items()]))
