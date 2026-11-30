"""Verify the historical fixture through its first entry call site."""

import json
from pathlib import Path
import subprocess
import sys
import time


def main(binary, case, output):
    start = time.monotonic()
    # Direct stdout/stderr to files so an interrupted child retains its last phase.
    trace = output / (case + ".jsonl")
    errors = output / (case + ".stderr")
    with trace.open("w") as dst, errors.open("w") as err:
        try:
            child = subprocess.run([binary, case], timeout=8, stdout=dst, stderr=err)
            result = child.returncode
        except subprocess.TimeoutExpired:
            result = "timeout"
    records = [json.loads(line) for line in trace.read_text().splitlines()]
    good = False
    if result == 0 and [r["phase"] for r in records] == ["before-entry", "teardown"]:
        before, retired = records
        left_ns = ((before["deadline"] - before["observed_time"]) * before["timebase_numer"]
                   // before["timebase_denom"])
        mask = (1 << 2) | (1 << 9) | (1 << 15)
        good = (before["rip"] == (0x4006 if case == "rsm" else 0x4000)
                and before["rflags"] == 0x102 and before["debugctl"] == (0 if case == "step" else 2)
                and before["efer"] == 0x500 and before["entry_controls"] & mask == mask
                and not before["entry_controls"] & (1 << 10)
                and 0 < left_ns <= 1_000_000_000
                and retired["vcpu_status"] == retired["vm_status"] == 0)
    summary = {"case": case, "return_code": result, "elapsed_seconds": time.monotonic() - start,
               "preparation_verified": good, "guest_entries": 0}
    (output / (case + ".json")).write_text(json.dumps(summary, indent=2) + "\n")
    print(summary, records, errors.read_text())
    return 0 if good else 1


if __name__ == "__main__":
    raise SystemExit(main(Path(sys.argv[1]).resolve(), sys.argv[2], Path(sys.argv[3])))
