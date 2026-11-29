"""Execute the two host-gated NeverD virtual-tail tests on AArch64."""

import hashlib
import json
import platform
import subprocess
import tempfile
from pathlib import Path


root = Path(__file__).resolve().parent
inputs = json.loads((root / "inputs.json").read_text())


def checked_file(name, expected_digest):
    path = root / name
    if hashlib.sha256(path.read_bytes()).hexdigest() != expected_digest:
        raise ValueError(f"Input changed: {name}")
    return path


if platform.system() != "Linux" or platform.machine() != "aarch64":
    raise RuntimeError("These tests require a native Linux AArch64 runner")
results = []
with tempfile.TemporaryDirectory() as scratch:
    executable = Path(scratch) / "virtual-tail"
    for name, case in inputs["cases"].items():
        assembly = checked_file(case["assembly"], case["assembly_sha256"])
        checked_file(case["checks"], case["checks_sha256"])
        for route, source in case["routes"].items():
            source_file = checked_file(source["file"], source["sha256"])
            for optimization in ("-O0", "-O2"):
                subprocess.run(
                    [
                        "clang", "-std=c17", "-fno-strict-aliasing",
                        "-Wno-deprecated-non-prototype", optimization,
                        source_file, assembly, "-o", executable,
                    ],
                    check=True,
                )
                subprocess.run([executable], check=True)
                results.append(dict(case=name, route=route, optimization=optimization))
if len(results) != 18:
    raise RuntimeError(f"Expected 18 executions, observed {len(results)}")
report = dict(
    architecture=platform.machine(),
    compiler=subprocess.check_output(["clang", "--version"], text=True).splitlines()[0],
    revision=inputs["revision"],
    core_sha256=inputs["core_sha256"],
    inputs_sha256=hashlib.sha256((root / "inputs.json").read_bytes()).hexdigest(),
    executions=results,
)
(root / "result.json").write_text(json.dumps(report, indent=2) + "\n")
