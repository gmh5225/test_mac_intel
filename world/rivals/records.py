"""Stream binary record comparisons, storing only hashes and counts."""
from pathlib import Path
import hashlib, json, subprocess, sys

out = Path("evidence")
refs = dict(line.split() for line in (out / "commits.txt").read_text().splitlines())
meta = dict(refs, cpu=(out / "host.txt").read_text().splitlines()[1],
            compiler=(out / "host.txt").read_text(), flags=Path("rivals/compare.sh").read_text(),
            hashes=(out / "sha256.txt").read_text(), ci_sha=subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip())
(out / "meta.json").write_text(json.dumps(meta, sort_keys=True, indent=2))
def digest(name, args):
    with subprocess.Popen(["build/tools-" + name + "/decoder-snapshot", *args], stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE) as proc:
        h = hashlib.sha256()
        total = 0
        for chunk in iter(lambda: proc.stdout.read(262144), b""):
            h.update(chunk)
            total += len(chunk)
        counts = json.loads(proc.stderr.read())
        assert proc.wait() == 0 and total > 0
        return [counts, total, h.hexdigest()]

with (out / "serialized.jsonl").open("x") as log:
    for case in json.loads((out / "corpus.json").read_text()):
        for att in [0, 1]:
            for text, detail in [(0, 0), (0, 1), (1, 0), (1, 1)]:
                args = [str(case["bits"]), str(att), str(text), str(detail), "0", str(out / case["path"])]
                ref, word = (digest(v, args) for v in ["next", "word"])
                print(json.dumps([args, ref, word]), file=log, flush=True)
                assert ref == word, args
print("Matched all public scalar, SIMD and real streams in both syntaxes and all output modes.")
