#!/usr/bin/env python3
"""Score NeverD signature candidates and fail only on new-pack false names."""

from __future__ import annotations

import json
import re
import sys
from collections import defaultdict
from pathlib import Path

NEW_PACKS = {
    "boost-msvc",
    "libcurl-msvc",
    "lua-win",
    "openssl-msvc",
    "protobuf-msvc",
    "mingw-openssl",
    "mingw-libcurl",
    "mingw-lua",
    "mingw-lua50",
    "homebrew-openssl",
    "homebrew-boost",
    "macos-lua",
}

# MSVC maps omit the `f` flag on many assembler library entries. Accept
# section 0001 symbols that are not local L$ labels as truth as well.
_MAP_LINE = re.compile(
    r"^\s*(?P<sec>[0-9A-Fa-f]{4}):[0-9A-Fa-f]{8}\s+(?P<name>\S+)\s+"
    r"(?P<va>[0-9A-Fa-f]{8,16})\s+(?P<flags>(?:[fi] )*)\s*(?P<object>\S+)\s*$"
)

# Import settlement helpers from the checked-out signatures tree.
SIGS = Path(sys.argv[1])
sys.path.insert(0, str(SIGS / "scripts"))
import evaluate_probes  # noqa: E402


def parse_msvc_map(path: Path) -> dict[int, evaluate_probes.MapFunction]:
    functions: dict[int, evaluate_probes.MapFunction] = defaultdict(
        evaluate_probes.MapFunction
    )
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        match = _MAP_LINE.match(line)
        if not match:
            continue
        name = match.group("name")
        flags = match.group("flags").split()
        if match.group("sec") != "0001" and "f" not in flags:
            continue
        if "f" not in flags:
            if name.startswith(("L$", "$", ".")):
                continue
        address = int(match.group("va"), 16)
        entry = functions[address]
        entry.names.add(name)
        if ":" in match.group("object"):
            entry.from_library = True
    return dict(functions)


def names_agree(expected: set[str], got: str) -> bool:
    if got in expected:
        return True
    if got.startswith("_") and got[1:] in expected:
        return True
    return f"_{got}" in expected


def main() -> int:
    matches_path = Path(sys.argv[2])
    probe = Path(sys.argv[3])
    matches = json.loads(matches_path.read_text(encoding="utf-8"))
    functions = parse_msvc_map(probe.with_suffix(".map"))
    suggestions, disputed = evaluate_probes.candidate_names(matches)
    by_addr: dict[int, list[dict]] = defaultdict(list)
    for row in matches:
        by_addr[int(row["addr"], 16)].append(row)

    correct = 0
    wrong = []
    new_wrong = []
    library_functions = sum(1 for item in functions.values() if item.from_library)
    new_correct = {name: 0 for name in sorted(NEW_PACKS)}
    for address, name in sorted(suggestions.items()):
        expected = functions.get(address)
        libs = sorted({row.get("library", "") for row in by_addr[address]})
        if expected is not None and names_agree(expected.names, name):
            if expected.from_library:
                correct += 1
                for lib in libs:
                    if lib in new_correct:
                        new_correct[lib] += 1
            continue
        item = {
            "addr": hex(address),
            "name": name,
            "map": sorted(expected.names) if expected else [],
            "libraries": libs,
        }
        wrong.append(item)
        if NEW_PACKS.intersection(libs):
            new_wrong.append(item)

    report = {
        "probe": probe.name,
        "library_functions": library_functions,
        "candidate_correct": correct,
        "candidate_wrong": len(wrong),
        "candidate_disputed": len(disputed),
        "new_pack_correct": {k: v for k, v in new_correct.items() if v},
        "new_pack_wrong": new_wrong,
        "wrong": wrong[:40],
    }
    print(json.dumps(report, indent=2))
    return 1 if new_wrong else 0


if __name__ == "__main__":
    sys.exit(main())
