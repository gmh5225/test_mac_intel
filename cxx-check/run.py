"""Confirm that the public x86 C++ exception tests reach their success output."""
import hashlib
import json
from pathlib import Path
import subprocess

tests = json.loads(Path("cxx-check/inputs.json").read_text())
assert len(tests) == 14
for sample, case in tests.items():
    original = Path("inputs", case["file"]).resolve()
    assert original.is_relative_to(Path("inputs").resolve())
    raw = original.read_bytes()
    digest = hashlib.sha256(raw).hexdigest()
    assert digest == case["sha"]
    pe = int.from_bytes(raw[60:64], "little")
    assert raw[pe:pe+6] == b"PE\x00\x00L\x01"
    result = subprocess.run([str(original)], capture_output=True, timeout=30)
    print("CXX_RESULT", sample, digest, result.returncode, result.stdout.strip().decode(),flush=True)
    assert not result.returncode and result.stdout.strip() == b"C++ EH probe passed"
print("PASSED_CXX", len(tests))
