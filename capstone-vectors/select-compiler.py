from pathlib import Path
import os
import sys

policy, profile, log, *args = sys.argv[1:]
compiler = args[0]
src = Path(args[args.index("-c") + 1])
unit = src.name
groups = {
    "stream": unit.startswith("SStream"),
    "printers": "InstPrinter" in unit,
    "mapping": unit in ("Mapping.c", "AliasMapping.c", "AliasPatternLookup.c", "MCInstStorage.c")
        or (unit.endswith("Mapping.c") and unit != "X86Mapping.c"),
}
enabled = groups[policy]
if enabled:
    args.insert(1,"-fprofile-use="+profile)
with open(log,"ab",buffering=0) as f:
    f.write(f"{unit}\t{int(enabled)}\n".encode())
os.execvp(compiler,args)
