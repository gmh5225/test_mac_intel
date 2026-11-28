#!/usr/bin/env python3
"""Execute each skipped KVM comparison on its own and retain its actual disposition."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
from xml.etree import ElementTree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    out = args.output.resolve()
    report = json.loads((out / "software.json").read_text())
    descriptor = json.loads((out / "kvm.json").read_text())
    binary = args.build.resolve() / "bin/NeverDX64PagedExecutionTests"
    comparisons = []
    if descriptor.get("api_version") == 12:
        for case in report["cases"]:
            if case["status"] != "skipped" or "KVM" not in case["reason"]:
                continue
            name = case["name"]
            xml = out / (name + ".xml")
            command = [binary, "--gtest_filter=" + name, "--gtest_output=xml:" + str(xml)]
            with (out / (name + ".log")).open("w") as log:
                result = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT)
            root = ElementTree.parse(xml).getroot()
            test, = root.iter("testcase")
            if test.get("classname") + "." + test.get("name") != name or result.returncode:
                raise RuntimeError(f"Native comparison failed: {name}")
            observed = {"name": name, "result": test.get("result")}
            skipped = test.find("skipped")
            if skipped is not None:
                observed["reason"] = skipped.get("message")
                if trace := shutil.which("strace"):
                    with (out / (name + ".open.log")).open("w") as log:
                        subprocess.run([trace, "-f", "-e", "trace=open,openat", "-P", "/dev/kvm",
                                        binary, "--gtest_filter=" + name],
                                       stdout=log, stderr=subprocess.STDOUT, check=True)
            else:
                observed["properties"] = {p.get("name"): p.get("value") for p in test.iter("property")}
            comparisons.append(observed)
    result = {"source_commit": report["source_commit"], "kvm": descriptor, "comparisons": comparisons}
    (out / "kvm-comparisons.json").write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result))


if __name__ == "__main__":
    main()
