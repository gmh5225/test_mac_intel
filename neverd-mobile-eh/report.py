"""Require all ten JSON receipts for this workflow revision, including controls."""

import json
import os
from pathlib import Path
import sys

from desktop import SUITES, observations
from mobile import ANDROID, GROUPS, PROGRAMS, TARGETS, arguments, validated_rows


def read(path):
    return json.loads(path.read_text())


def validate_mobile(target, folder, summary):
    programs = summary["programs"]
    expected = {name: (0 if target == "iphoneos" else len(arguments(case)))
                for name, case in PROGRAMS.items()}
    if {name: p["case"] for name, p in programs.items()} != PROGRAMS:
        raise ValueError(f"Incomplete program list on {target}")
    if ({name: p["comparisons"] for name, p in programs.items()} != expected
            or summary["comparisons"] != sum(expected.values())):
        raise ValueError(f"Incomplete comparisons on {target}")
    if target == ANDROID:
        replay = read(folder / "comparisons.json")
        wanted = [(name, arg) for name, case in PROGRAMS.items() for arg in arguments(case)]
        actual = [(r["label"], r["arg"]) for r in replay["results"] if r["match"] is True]
        if (replay["source"] != summary["revision"] or replay.get("no_new_privs") is not True
                or len(replay["results"]) != len(wanted) or sorted(actual) != sorted(wanted)):
            raise ValueError("Incomplete QEMU run")
    for group in GROUPS:
        validated_rows(group, target, read(folder / (group + ".json")))
    return sum(expected.values())


def validate_desktop(target, folder, summary):
    if summary["suites"] != SUITES[target]:
        raise ValueError(f"Incomplete desktop matrix on {target}")
    for name, expected in SUITES[target].items():
        values = list(observations(name, read(folder / (name + ".json"))))
        if len(values) != expected or not all(v is True for v in values):
            raise ValueError(f"Incomplete {name} results on {target}")
    return sum(SUITES[target].values())


def report(root, revision):
    lines = ["## NeverD exception checks", "", f"Workflow revision `{revision}`", "",
             "| Target | Coverage | Observations passed |", "| --- | --- | ---: |"]
    environments = {
        "iphoneos": "ARM64 device SDK, 22 links only",
        "iphonesimulator": "iOS 18.5 Simulator, 22 programs",
        "x86_64-linux-android": "Android 35 emulator, 22 programs",
        ANDROID: "QEMU user mode, Android 13 Bionic, 22 programs",
    }
    for kind, matrix in [("mobile", TARGETS), ("desktop", SUITES)]:
        for target in matrix:
            folder = root / f"neverd-{kind}-{target}"
            meta = read(folder / "summary.json")
            if meta["target"] != target or meta["revision"] != revision:
                raise ValueError(f"Wrong target or revision in {folder}")
            if kind == "mobile":
                count = validate_mobile(target, folder, meta)
                detail = environments[target]
            else:
                count = validate_desktop(target, folder, meta)
                detail = ", ".join(SUITES[target])
            lines.append(f"| {target} | {detail} | {count} |")
    lines.extend(["", "Desktop counts include original-program and runtime controls.",
                  "No physical devices are used. Source qualification runs separately."])
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    markdown = report(Path(sys.argv[1]), os.environ["GITHUB_SHA"])
    print(markdown)
    with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as stream:
        stream.write(markdown)
