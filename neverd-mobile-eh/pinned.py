"""Download only repository fixtures listed by full Git revision and SHA-256."""

import hashlib
from pathlib import Path
import re
import subprocess

BASE = "https://raw.githubusercontent.com/NeverSight/NeverD"


def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def get_inputs(source, folder, target=None, triple=None):
    directory = source.get("directory", "mobile-eh")
    if not re.fullmatch(r"[a-z0-9-]+", directory):
        raise ValueError(directory)
    folder.mkdir(parents=True)
    for name, expected in source["sha256"].items():
        if triple and "/" in name and not name.startswith(triple + "/"):
            continue
        if target and name.endswith(".tar.gz") and name != target + ".tar.gz":
            continue
        revision = source.get("revisions", {}).get(name, source["commit"])
        if (not re.fullmatch("[0-9a-f]{40}", revision) or
                not re.fullmatch(r"[A-Za-z0-9._+-]+(?:/[A-Za-z0-9._+-]+)*", name) or
                ".." in Path(name).parts):
            raise ValueError(name)
        path = folder / name
        path.parent.mkdir(parents=True, exist_ok=True)
        url = f"{BASE}/{revision}/.github/{directory}/{name}"
        subprocess.run(["curl", "-fsSL", "--retry", "3", "-o", path, url], check=True)
        if digest(path) != expected:
            raise ValueError(f"Input checksum mismatch for {name}")
