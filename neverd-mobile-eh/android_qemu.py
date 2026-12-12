"""Replay the Android artifact on Linux with QEMU user mode and local Bionic.

Supply the Android artifact directory and an ARM64 runtime directory containing
linker64, libc.so, libdl.so and libm.so from the same Android system. The
runtime stays local. The host kernel services syscalls, so this does not test
the Android package manager or on-device execution.
"""

import argparse
import json
from pathlib import Path
import resource
import subprocess
import tempfile

from mobile import ANDROID, digest


CASES = ("scalar", "pinned", "defer", "registered", "optimized", "fatal", "unwind", "abort")
LEVELS = {"registered", "optimized", "fatal"}
NORMAL = {
    "scalar": "cleanup\nnormal = 0\ncleanup\ncaught 42\nexception = 42\n",
    "unwind": "drop 5\nreturn 12\n",
    "abort": "drop 5\nreturn 12\n",
    "fatal": "7\n",
    "pinned": "20\n",
}


def matches(case, arg, original, translated):
    code, output = original
    if not arg:
        valid = output == NORMAL[case] if case in NORMAL else "goexitWithDefer =" in output
        return code == 0 and valid and original == translated
    if case == "unwind":
        return original == translated == (0, "hook\ndrop -19\ncaught -19\n")
    # Go stacks carry process addresses and abort diagnostics depend on the host.
    expected = {
        "abort": (134, "hook"),
        "fatal": (2, "fatal error: terminal control"),
        "pinned": (2, "panic: non-nil"),
    }.get(case, (2, "panic: unrecovered"))
    return all((status, out.partition("\n")[0]) == expected
               for status, out in [original, translated])


def execute(qemu, root, artifact, path, arg):
    command = [qemu, "-L", str(root), "-E", f"LD_LIBRARY_PATH={artifact}:{root}", str(path)]
    if arg:
        command.append(arg)
    run = subprocess.run(command, cwd=root, env={"LANG": "C", "GOMAXPROCS": "2"},
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=40)
    status = run.returncode if run.returncode >= 0 else 128 - run.returncode
    return status, run.stdout.decode(errors="replace").replace("\r\n", "\n")


def replay(qemu, artifact, root):
    summary = json.loads((artifact / "summary.json").read_text())
    programs = summary["programs"]
    expected = {f"{case}-{view}-O{level}": case
                for case in CASES for view in ("high", "llvm")
                for level in ([0, 2] if case in LEVELS else [2])}
    if summary["target"] != ANDROID or expected != {k: v["case"] for k, v in programs.items()}:
        raise ValueError("unexpected Android fixture matrix")
    if digest(artifact / "libc++_shared.so") != summary["libc++_shared.so"]:
        raise ValueError("NDK runtime checksum mismatch")
    rows = []
    for label, case in expected.items():
        original, translated = artifact / ("original-" + case), artifact / label
        for part, path in [("original", original), ("translated", translated)]:
            if digest(path) != programs[label][part]:
                raise ValueError(f"checksum mismatch for {path.name}")
        args = [""] if case == "scalar" else ["", "panic" if case in ("abort", "unwind") else "crash"]
        for arg in args:
            before = execute(qemu, root, artifact, original, arg)
            after = execute(qemu, root, artifact, translated, arg)
            rows.append(dict(label=label, case=case, arg=arg, original=before,
                             translated=after, match=matches(case, arg, before, after)))
    return dict(source=summary["revision"], environment="QEMU user mode", results=rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("artifact", type=Path)
    parser.add_argument("runtime", type=Path)
    parser.add_argument("--qemu", default="qemu-aarch64")
    parser.add_argument("--output", type=Path, default=Path("comparisons.json"))
    args = parser.parse_args()
    artifact = args.artifact.resolve()
    runtime = args.runtime.resolve()
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "system/bin").mkdir(parents=True)
        (root / "linkerconfig").mkdir()
        libs = ["linker64", "libc.so", "libdl.so", "libm.so"]
        for name in libs:
            (root / name).symlink_to(runtime / name)
        (root / "system/bin/linker64").symlink_to(root / "linker64")
        (root / "linkerconfig/ld.config.txt").write_text(
            f"dir.samples = {artifact}\n[samples]\nnamespace.default.search.paths = {root}:{artifact}\n")
        receipt = replay(args.qemu, artifact, root)
        receipt["runtime"] = {name: digest(root / name) for name in libs}
        receipt["qemu"] = subprocess.check_output([args.qemu, "--version"], text=True).splitlines()[0]
    args.output.write_text(json.dumps(receipt, indent=2) + "\n")
    rows = receipt["results"]
    passed = sum(row["match"] for row in rows)
    print(f"{passed}/{len(rows)} comparisons matched")
    if passed != len(rows):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
