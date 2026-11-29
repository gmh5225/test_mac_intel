"""Verify the x64 execution control and record guest BTF and out-of-SMM RSM."""

import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys


def classify(row):
    if not row["long_mode"] or row["cpl"] != 0:
        return "unexpected"
    if row["case"] == "control":
        return "passed" if row["exit"] == 8 and int(row["r8"], 16) == 0x1122334455667788 else "unexpected"
    if row["case"] == "rsm":
        valid = (row["exit"] == 0x1002 and row.get("vector") == 6 and "error_code" not in row
                 and row["site"] == "rsm" and row.get("site_bytes") == "0faa")
        return "outside-smm-ud" if valid else "unexpected"
    if int(row["rcx"], 16) != 0x1d9:
        return "unexpected"
    if row["exit"] == 8:
        if int(row["completion_marker"], 16) != 0x6274665f646f6e65:
            return "unexpected"
        initial, toggled, restored = (int(row[key], 16) for key in ("initial", "toggled", "restored"))
        if restored == initial and toggled == (initial ^ 2):
            return "retained"
        if restored == toggled == initial:
            return "not-retained"
        return "unexpected"
    sites = {"read_initial": "0f32", "write_toggle": "0f30", "read_toggle": "0f32",
             "write_restore": "0f30", "read_restore": "0f32"}
    if row.get("site") not in sites or row.get("site_bytes") != sites[row["site"]]:
        return "unexpected"
    if row["exit"] == 0x1002 and row.get("vector") == 13 and row.get("error_code") == 0:
        return "guest-msr-gp"
    if row["exit"] == 0x1000 and row.get("msr_exit") == 0x1d9:
        return "guest-msr-intercepted"
    return "unexpected"


def main(binary, directory):
    binary = binary.resolve()
    rows = {}
    for case in ("control", "rsm", "btf"):
        try:
            child = subprocess.run([binary, case], text=True, capture_output=True, timeout=20)
        except subprocess.TimeoutExpired:
            rows[case] = {"status": "timeout"}
            continue
        if child.returncode != 0:
            rows[case] = {"status": "fixture-failed", "exit_code": child.returncode,
                          "diagnostic": child.stderr.strip(), "output": child.stdout.strip()}
            continue
        row = json.loads(child.stdout)
        row["status"] = classify(row) if row["case"] == case else "unexpected"
        rows[case] = row
    receipt = {"source_commit": os.getenv("GITHUB_SHA"), "binary_sha256": hashlib.sha256(binary.read_bytes()).hexdigest(),
               "cases": rows, "native_smm_returns_with_btf": 0}
    text = json.dumps(receipt, indent=2) + "\n"
    (directory / "whp-execution.json").write_text(text)
    print(text, end="")
    return 0 if all(row["status"] not in {"timeout", "fixture-failed", "unexpected"} for row in rows.values()) else 1


if __name__ == "__main__":
    raise SystemExit(main(Path(sys.argv[1]), Path(sys.argv[2])))
