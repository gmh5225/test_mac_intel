"""Calibrated pairs. Do not select the best run or discard slow observations."""

from pathlib import Path
from statistics import median
import hashlib
import json
import subprocess
import sys


clients = ["next", "word", "perf"]
if Path("build/world-start").exists():
    clients.append("start")


def go(client, library, arch, mode, name, reps):
    path = f"samples/{name}.text"
    cmd = [f"build/world-{client}", library, arch, mode, str(reps), path]
    result = subprocess.run(cmd, check=True, capture_output=True, text=True)
    row = json.loads(result.stdout)
    if not row["ok"] or not row["bytes"]:
        raise RuntimeError(cmd)
    return row


def paired(arch, name, mode, rivals):
    libraries = {client: (client, "capstone") for client in clients}
    if "iced" in rivals and mode == "detail":
        libraries["iced-info"] = ("next", "iced-info")
    libraries.update({s: ("next", s) for s in rivals})

    def run(label, reps):
        return go(*libraries[label], arch, mode, name, reps)

    warm = {label: run(label, 0) for label in libraries}

    def meta(row):
        return tuple(row[k] for k in ("ok", "bad", "sum", "bytes"))

    if len({meta(warm[k]) for k in clients}) != 1:
        raise RuntimeError((arch, name, mode, warm))
    rows = {label: [] for label in libraries}
    for pair in range(12):
        sequence = list(libraries)
        if pair % 2:
            sequence.reverse()
        for label in sequence:
            row = run(label, warm[label]["repeats"])
            if meta(row) != meta(warm[label]):
                raise RuntimeError((label, name, mode, row))
            rows[label].append(row)
    data = {label: [r["cpu_ns"] / r["repeats"] for r in rr] for label, rr in rows.items()}
    med = {k: round(median(v), 3) for k, v in data.items()}
    print(
        name,
        mode,
        med,
        "next/word",
        round(med["next"] / med["word"], 3),
        "wins",
        sum(a > b for a, b in zip(data["next"], data["word"])),
        flush=True,
    )
    Path(f"evidence/{name}-{mode}.json").write_text(json.dumps(rows) + "\n")


for case in sys.argv[1:]:
    arch, name, *rivals = case.split(":")
    if "iced" in rivals:
        boundary = {key: go(key, "capstone", arch, "boundaries", name, 1)
                    for key in clients}
        boundary["iced"] = go("next", "iced", arch, "boundaries", name, 1)
        if any(len({boundary[v][k] for v in clients}) != 1
               for k in ("sum", "ok", "bad")):
            raise RuntimeError(boundary)
        with Path("evidence/boundaries.txt").open("a") as f:
            print(name, json.dumps(boundary), file=f)
    for mode in ("scan", "format", "detail"):
        paired(arch, name, mode, rivals)
