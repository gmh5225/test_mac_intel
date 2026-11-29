#!/usr/bin/env python3
"""Measure KVM access and run the native CPU comparisons in separate processes."""
import argparse
import fcntl
import hashlib
import json
import os
from pathlib import Path
import shutil
import stat
import subprocess
from xml.etree import ElementTree

from software_semantics import CET_FAST_KVM, CET_KVM, EXECUTION_COUNTS, KVM_ORACLE, MODE

NATIVE_TESTS = (
    MODE + "SoftwareSmmSaveMapAndEditedRsmMatchKvm",
    KVM_ORACLE,
    MODE + "OriginalDeadlineMsrsAndPendingEdgesMatchKvm",
)


def probe_device():
    device = Path("/dev/kvm")
    result = {"euid": os.geteuid(), "egid": os.getegid(), "groups": os.getgroups()}
    try:
        info = device.stat()
        result.update(mode=oct(stat.S_IMODE(info.st_mode)), owner=info.st_uid, group=info.st_gid,
                      device=[os.major(info.st_rdev), os.minor(info.st_rdev)])
        with device.open("r+b", buffering=0) as stream:
            result["api_version"] = fcntl.ioctl(stream, 0xAE00)
    except OSError as error:
        result.update(errno=error.errno, error=error.strerror)
    return result


def compare(binary, out, name):
    xml = out / (name + ".xml")
    command = [binary, "--gtest_filter=" + name, "--gtest_output=xml:" + str(xml)]
    before = probe_device()
    with (out / (name + ".log")).open("w") as log:
        process = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT)
    after = probe_device()
    if not xml.is_file():
        return {"name": name, "result": "failed", "before": before, "after": after,
                "returncode": process.returncode, "reason": "No test XML produced"}
    test, = ElementTree.parse(xml).iter("testcase")
    if test.get("classname") + "." + test.get("name") != name or test.get("status") != "run":
        raise ValueError(f"Incorrect test in KVM receipt for {name}")
    observed = {"name": name, "result": test.get("result"), "before": before, "after": after}
    if process.returncode or test.find("failure") is not None:
        observed.update(result="failed", returncode=process.returncode,
                        failures=[failure.get("message") for failure in test.iter("failure")],
                        properties={p.get("name"): p.get("value") for p in test.iter("property")})
        return observed
    skipped = test.find("skipped")
    if skipped is None:
        prop, expected = EXECUTION_COUNTS[name]
        observed["properties"] = {p.get("name"): p.get("value") for p in test.iter("property")}
        if test.get("result") != "completed" or observed["properties"].get(prop) != str(expected):
            raise ValueError(f"Missing {expected} native observations for {name}")
    else:
        observed["reason"] = skipped.get("message")
        if test.get("result") != "skipped" or "KVM" not in observed["reason"]:
            raise ValueError(f"Unexpected disposition for {name}")
        if trace := shutil.which("strace"):
            with (out / (name + ".open.log")).open("w") as log:
                subprocess.run([trace, "-f", "-e", "trace=open,openat", "-P", "/dev/kvm",
                                binary, "--gtest_filter=" + name],
                               stdout=log, stderr=subprocess.STDOUT, check=True)
    return observed


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("source", "build", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=True)
    source = subprocess.check_output(["git", "-C", args.source, "rev-parse", "HEAD"], text=True).strip()
    binary = args.build.resolve() / "bin/NeverDX64PagedExecutionTests"
    with binary.open("rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    tests = list(NATIVE_TESTS)
    if (args.source / "unittests/translate/x86/X86ModeInterruptRouterKvmTests.inc").is_file():
        tests.append(MODE + "OriginalPeerIpiAndDeviceInterruptsMatchKvm")
    if (args.source / "unittests/translate/x86/X86ModeCETSupervisorTests.inc").is_file():
        tests.extend(CET_KVM)
    if (args.source / "unittests/translate/x86/X86ModeCETSystemTests.inc").is_file():
        tests.append(CET_FAST_KVM)
    results = {"source_commit": source, "test_binary_sha256": digest, "kvm": probe_device(),
               "comparisons": [compare(binary, out, name) for name in tests]}
    (out / "kvm-comparisons.json").write_text(json.dumps(results, indent=2) + "\n")
    print(json.dumps(results))
    return int(any(row["result"] == "failed" for row in results["comparisons"]))


if __name__ == "__main__":
    raise SystemExit(main())
