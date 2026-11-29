#!/usr/bin/env python3
"""Compile the original user CET instructions and record observed hardware faults."""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--neverc", required=True)
parser.add_argument("--output", required=True, type=Path)
args = parser.parse_args()
source = Path(__file__).with_suffix(".c").resolve()
rows = []
with tempfile.TemporaryDirectory(prefix="cet-userspace-") as work:
    binding = Path(work) / "check"
    for compiler in ("clang", args.neverc):
        for opt in ("-O0", "-O2"):
            subprocess.run([compiler, opt, "-mshstk", source, "-o", binding], check=True)
            result = subprocess.run([binding], capture_output=True, text=True)
            rows.append(dict(compiler=compiler, opt=opt, code=result.returncode,
                             status={0: "passed", 77: "unavailable"}.get(result.returncode, "failed"),
                             output=result.stdout, diagnostics=result.stderr))
args.output.write_text(json.dumps(rows, indent=2) + "\n")
print(args.output.read_text())
raise SystemExit(any(row["status"] == "failed" for row in rows))
