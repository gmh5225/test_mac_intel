"""Compare rebuilt Intel Mac originals with the two pinned C projections."""

import hashlib
import json
from pathlib import Path
import subprocess
import tarfile
import tempfile

from pinned import digest


def materialize(archive, case, baseline, folder):
    # The old binaries included their build paths. Verify the source bytes
    # against the fresh baseline, and verify every file in the translated build.
    sources = baseline.get("sources") or {
        name: baseline["source_sha256"] for name in ("fixture.rs", "fixture.cpp")
        if name in case["inputs"]
    }
    if not sources or any(case["inputs"].get(f) != h for f, h in sources.items()):
        raise ValueError("The original and translated builds have different fixture sources")
    for name, expected in case["inputs"].items():
        if Path(name).is_absolute() or ".." in Path(name).parts:
            raise ValueError(name)
        contents = archive.extractfile("blobs/" + expected).read()
        if hashlib.sha256(contents).hexdigest() != expected:
            raise ValueError(name)
        (folder / name).parent.mkdir(parents=True, exist_ok=True)
        (folder / name).write_bytes(contents)


def observe(binary, reference, folder):
    stderr = subprocess.STDOUT if "output" in reference else subprocess.PIPE
    result = subprocess.run([binary, *reference["args"]], cwd=folder, stdout=subprocess.PIPE,
                            stderr=stderr, timeout=60)
    if "output" in reference:
        return result.returncode, result.stdout
    return result.returncode, result.stdout, result.stderr


def compare(bundle, originals, receipt):
    translated_host = subprocess.run(["sysctl", "-n", "sysctl.proc_translated"],
                                     capture_output=True, text=True)
    if translated_host.stdout.strip() not in ("", "0"):
        raise RuntimeError("Expected an Intel runner")
    receipt.parent.mkdir(parents=True)
    captured = json.loads((originals / "receipt.json").read_text())
    results = dict(bundle_sha256=digest(bundle), cases={})
    with tarfile.open(bundle, "r:gz") as archive:
        manifest = json.load(archive.extractfile("manifest.json"))
        for label, case in manifest["cases"].items():
            key = case["source_artifact_case"]
            baseline = captured[key]
            original = originals / key / "original"
            if digest(original) != baseline["sha256"]:
                raise ValueError(key)
            with tempfile.TemporaryDirectory() as temp:
                folder = Path(temp)
                materialize(archive, case, baseline, folder)
                for tool, *args in case["steps"]:
                    if tool not in ("clang", "rustc"):
                        raise ValueError(tool)
                    if tool == "rustc":
                        args.insert(0, "+1.93.1")
                    subprocess.run([tool, *args], cwd=folder, check=True, timeout=120)
                translated = folder / "translated"
                record = dict(original=baseline["sha256"], historical=case["original_sha256"],
                              translated=digest(translated), checks=[])
                results["cases"][label] = record
                for reference in baseline["runs"]:
                    keys = ["output"] if "output" in reference else ["stdout", "stderr"]
                    expected = (reference["status"], *(reference[k].encode() for k in keys))
                    a = observe(original, reference, folder)
                    b = observe(translated, reference, folder)
                    match = a == b == expected
                    record["checks"].append(dict(args=reference["args"], original=a[0],
                                                 translated=b[0], match=match))
                    receipt.write_text(json.dumps(results, indent=2) + "\n")
                    if not match:
                        raise RuntimeError((label, reference["args"], a, b, expected))
                    print(label, reference["args"], "matched", flush=True)
