"""Make a separate, name-ordered libxed.a for reproducible ELF benchmark links."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


def digest(data):
    return hashlib.sha256(data).hexdigest()


def order_xed(ar, source, output):
    if output.exists():
        raise FileExistsError(f"{output} already exists")
    original = source.read_bytes()
    if not original.startswith(b"!<arch>\n"):
        raise ValueError("expected a regular, non-thin libxed.a")
    names = subprocess.check_output([ar, "t", source], text=True).splitlines()
    if not names or not all(re.fullmatch(r"[a-zA-Z0-9_][a-zA-Z0-9_.-]*\.o", n) for n in names):
        raise ValueError("expected a nonempty archive of plain .o member names")
    if len(set(names)) != len(names):
        raise ValueError("duplicate object name in libxed.a")

    members = {}
    with tempfile.TemporaryDirectory() as scratch:
        # Read one object at a time. Never extract paths supplied by the archive.
        for name in sorted(names):
            data = subprocess.check_output([ar, "p", source, name])
            members[name] = digest(data)
            with (Path(scratch) / name).open("xb") as obj:
                obj.write(data)
        subprocess.run([ar, "rcsD", "ordered.a", *members], cwd=scratch, check=True)
        ordered = (Path(scratch) / "ordered.a").read_bytes()

    if source.read_bytes() != original:
        raise ValueError("libxed.a changed while reading its members")
    with output.open("xb") as dst:
        dst.write(ordered)
    return {"source_sha256": digest(original), "ordered_sha256": digest(ordered),
            "members": members}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--ar", default="llvm-ar", help="llvm-ar executable")
    args = parser.parse_args()
    ar = shutil.which(args.ar)
    if not ar:
        parser.error(f"cannot find {args.ar}")
    try:
        report = order_xed(Path(ar).absolute(), args.source.absolute(), args.output)
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        parser.error(str(error))
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
