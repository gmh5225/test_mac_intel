"""Calibrated pairs. Do not select the best run or discard slow observations."""

from pathlib import Path
from statistics import median
import hashlib
import json
import subprocess
import sys


def go(client, library, arch, mode, name, reps):
    path = f"samples/{name}.text"
    cmd = [f"build/world-{client}", library, arch, mode, str(reps), path]
    result = subprocess.run(cmd, check=True, capture_output=True, text=True)
    row = json.loads(result.stdout)
    if not row["ok"] or not row["bytes"]:
        raise RuntimeError(cmd)
    return row


def paired(arch, name, mode, rivals):
    libraries = {"next": ("next", "capstone"), "word": ("word", "capstone")}
    libraries["prev"] = ("prev", "capstone")
    if "iced" in rivals and mode == "detail":
        libraries["iced-info"] = ("next", "iced-info")
    libraries.update({s: ("next", s) for s in rivals})

    def run(label, reps):
        return go(*libraries[label], arch, mode, name, reps)

    warm = {label: run(label, 0) for label in libraries}

    def meta(row):
        return tuple(row[k] for k in ("ok", "bad", "sum", "bytes"))

    if not meta(warm["next"]) == meta(warm["word"]) == meta(warm["prev"]):
        raise RuntimeError((arch, name, mode, warm))
    rows = {label: [] for label in libraries}
    for pair in range(8):
        sequence = list(libraries)
        if pair % 2:
            sequence.reverse()
        for label in sequence:
            row = run(label, warm[label]["repeats"])
            if meta(row) != meta(warm[label]):
                raise RuntimeError((label, name, mode, row))
            rows[label].append(row)
    data = {label: [r["ns_per_insn"] for r in rr] for label, rr in rows.items()}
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


# Whole sections are always measured. These extra intervals start at
# the beginning of the longest contiguous run where both decoders
# agreed on all boundaries (including invalid bytes) on the pinned input.
# Do not carry offsets to a new build or use timing to choose an interval.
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


for case in sys.argv[1:]:
    arch, name, *rivals = case.split(":")
    if name.endswith("-common"):
        name = common_span(name.removesuffix("-common"))
    if "iced" in rivals:
        boundary = {key: go(key, "capstone", arch, "boundaries", name, 1)
                    for key in ("next", "prev", "word")}
        boundary["iced"] = go("next", "iced", arch, "boundaries", name, 1)
        if any(len({boundary[v][k] for v in ("next", "prev", "word")}) != 1
               for k in ("sum", "ok", "bad")):
            raise RuntimeError(boundary)
        if name.endswith("-common") and any(
            boundary["word"][k] != boundary["iced"][k]
            for k in ("sum", "ok", "bad", "bytes")
        ):
            raise RuntimeError(boundary)
        with Path("evidence/boundaries.txt").open("a") as f:
            print(name, json.dumps(boundary), file=f)
    for mode in ("scan", "format", "detail"):
        paired(arch, name, mode, rivals)
