#!/usr/bin/env python3
"""Score NeverD signature candidates and fail only on new-pack false names."""

from __future__ import annotations

import json
import sys
from collections import defaultdict
from pathlib import Path

NEW_PACKS = {
    "boost-msvc",
    "libcurl-msvc",
    "lua-win",
    "openssl-msvc",
    "protobuf-msvc",
}

# Import settlement helpers from the checked-out signatures tree.
SIGS = Path(sys.argv[1])
sys.path.insert(0, str(SIGS / "scripts"))
import evaluate_probes  # noqa: E402


def main() -> int:
    matches_path = Path(sys.argv[2])
    probe = Path(sys.argv[3])
    matches = json.loads(matches_path.read_text(encoding="utf-8"))
    functions = evaluate_probes.probe_functions(probe)
    suggestions, disputed = evaluate_probes.candidate_names(matches)
    by_addr: dict[int, list[dict]] = defaultdict(list)
    for row in matches:
        by_addr[int(row["addr"], 16)].append(row)

    correct = 0
    wrong = []
    new_wrong = []
    library_functions = sum(1 for item in functions.values() if item.from_library)
    for address, name in sorted(suggestions.items()):
        expected = functions.get(address)
        libs = sorted({row.get("library", "") for row in by_addr[address]})
        if expected is not None and name in expected.names:
            if expected.from_library:
                correct += 1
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
        "new_pack_wrong": new_wrong,
        "wrong": wrong[:40],
    }
    print(json.dumps(report, indent=2))
    return 1 if new_wrong else 0


if __name__ == "__main__":
    sys.exit(main())
