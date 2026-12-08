from pathlib import Path
import os
import sys

policy, profile, log, *args = sys.argv[1:]
compiler = args[0]
src = Path(args[args.index("-c") + 1])
unit = src.name
# Both cohorts keep opcode readers and the fixed-width iterator TUs at their
# ordinary compiler settings. The second cohort adds the specialized printers.
generic = (
    unit in ("Mapping.c", "AliasMapping.c", "AliasPatternLookup.c", "MCInstStorage.c") or
    unit.startswith("SStream") or "InstPrinter" in unit or
    (unit.endswith("Mapping.c") and unit != "X86Mapping.c")
)
specialized = (
    unit.startswith("X86") and ("Output" in unit or "Fallback" in unit) and
    unit not in ("X86Vex32Output.c", "X86Sse64Output.c", "X86PublicOutput.c")
)
specialized |= unit in ("X86Mapping.c","X86PrinterAccess.c","X86PostPrinter.c",
                        "AArch64RegisterNameOutput.c","RISCVRegisterAppend.c")
assert policy in ("generic","writer")
enabled = generic or (policy == "writer" and specialized)
if enabled:
    args.insert(1,"-fprofile-use="+profile)
with open(log,"ab",buffering=0) as f:
    f.write(f"{unit}\t{int(enabled)}\n".encode())
os.execvp(compiler,args)
