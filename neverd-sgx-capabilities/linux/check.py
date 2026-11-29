"""Record native single-step, branch-step and the x64 user-mode RSM fault."""

import hashlib
import json
import os
from pathlib import Path
import platform
import signal
import subprocess
import sys


def classify(case, row):
    if row["case"] != case or row["entry_offset"] != (6 if case == "rsm" else 0):
        return "unexpected-entry"
    site = (row["stop_offset"], row.get("bytes_at_rip"))
    if case == "rsm":
        good = (site == (6, "0faa") and row["signal"] == signal.SIGILL and row["si_code"] == 2
                and row.get("vector") == 6 and row.get("signal_frame_error_slot") == 0)
        return "outside-smm-ud" if good else "unexpected-stop"
    if row["signal"] == signal.SIGTRAP and row["si_code"] == 2:  # TRAP_TRACE
        if site == (1, "eb02"):
            return "stepped-nop" if case == "step" else "block-step-stopped-after-nop"
        if case == "branch" and site == (5, "cc0f"):
            return "stepped-taken-branch"
    return "unexpected-stop"


def main(binary, report):
    binary = binary.resolve()
    cases = {}
    for case in ("step", "branch", "rsm"):
        try:
            child = subprocess.run([binary, case], timeout=8, text=True, capture_output=True)
        except subprocess.TimeoutExpired:
            cases[case] = {"status": "process-timeout"}
            continue
        if child.returncode:
            cases[case] = {"status": "fixture-error", "exit_code": child.returncode,
                           "diagnostic": child.stderr.strip(), "output": child.stdout.strip()}
            continue
        row = json.loads(child.stdout)
        row["status"] = classify(case, row)
        cases[case] = row
    cpu = next(line.split(":", 1)[1].strip() for line in Path("/proc/cpuinfo").read_text().splitlines()
               if line.startswith("model name"))
    observed = [row["status"] for row in cases.values()]
    controls = observed[:2] == ["stepped-nop", "stepped-taken-branch"]
    passed = controls and observed[2] == "outside-smm-ud"
    receipt = {"source_commit": os.getenv("GITHUB_SHA"), "kernel": platform.release(),
               "machine": platform.machine(), "cpu": cpu, "binary_sha256": hashlib.sha256(binary.read_bytes()).hexdigest(),
               "cases": cases, "branch_step_confirmed": controls, "outside_smm_comparison_passed": passed,
               "native_smm_returns_with_btf": 0}
    text = json.dumps(receipt, indent=2) + "\n"
    report.write_text(text)
    print(text, end="")
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main(Path(sys.argv[1]), Path(sys.argv[2])))
