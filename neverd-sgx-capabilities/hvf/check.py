"""Check the first native exception of each private Intel HVF guest."""

import hashlib
import json
import os
from pathlib import Path
import platform
import subprocess
import sys


def classify(case, row):
    entry = 0x4006 if case == "rsm" else 0x4000
    entry_controls = int(row["entry_controls"], 16)
    # VM entry loads DEBUGCTL and EFER, activates IA-32e mode and leaves SMM clear.
    required = (1 << 2) | (1 << 9) | (1 << 15)
    if (row["case"] != case or int(row["entry"], 16) != entry
            or int(row["rflags"], 16) != 0x102
            or int(row["debugctl"], 16) != (0 if case == "step" else 2)
            or entry_controls & required != required or entry_controls & (1 << 10)):
        return "unexpected-entry-state"
    if row["exit"] != 0:
        return "other-vm-exit"
    info = int(row["interrupt_info"], 16)
    vector = info & 0xff
    if not (info & (1 << 31)) or (info >> 8) & 7 != 3 or info & (1 << 11) or "error_code" in row:
        return "unexpected-interruption"
    rip = int(row["rip"], 16)
    site = row.get("bytes_at_rip")
    if case == "rsm":
        return "outside-smm-ud" if (vector, rip, site) == (6, 0x4006, "0faa") else "unexpected-rsm"
    if vector == 1 and int(row["qualification"], 16) & (1 << 14):
        if (rip, site) == (0x4001, "eb02"):
            return "stepped-nop" if case == "step" else "stepped-nop-with-btf"
        if case == "branch" and (rip, site) == (0x4005, "f40f"):
            return "stepped-taken-branch"
    return "unexpected-debug-trap"


def main(binary, output):
    binary = binary.resolve()
    rows = {}
    for case in ("step", "branch", "rsm"):
        try:
            child = subprocess.run([binary, case], capture_output=True, text=True, timeout=8)
        except subprocess.TimeoutExpired:
            rows[case] = {"status": "process-timeout"}
            continue
        if child.returncode:
            rows[case] = {"status": "fixture-error", "exit_code": child.returncode,
                          "diagnostic": child.stderr.strip(), "output": child.stdout.strip()}
            continue
        try:
            row = json.loads(child.stdout)
            row["status"] = classify(case, row)
        except (ValueError, TypeError, KeyError) as exc:
            row = {"status": "invalid-receipt", "diagnostic": str(exc), "output": child.stdout.strip()}
        rows[case] = row
    expected = ["stepped-nop", "stepped-taken-branch", "outside-smm-ud"]
    status = [row["status"] for row in rows.values()]
    receipt = {"source_commit": os.getenv("GITHUB_SHA"), "runner_image": os.getenv("ImageOS"),
               "macos": platform.mac_ver()[0], "machine": platform.machine(),
               "binary_sha256": hashlib.sha256(binary.read_bytes()).hexdigest(),
               "cases": rows, "branch_step_confirmed": status[:2] == expected[:2],
               "outside_smm_comparison_passed": status == expected, "native_smm_returns_with_btf": 0}
    result = json.dumps(receipt, indent=2) + "\n"
    output.write_text(result)
    print(result, end="")
    return 0 if status == expected else 1


if __name__ == "__main__":
    raise SystemExit(main(Path(sys.argv[1]), Path(sys.argv[2])))
