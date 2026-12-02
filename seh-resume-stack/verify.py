from pathlib import Path
import csv
import io
import json
import subprocess

root = Path(__file__).resolve().parent
subprocess.run(["clang", "--target=x86_64-pc-windows-msvc", "-c", "observe.s", "-o", "observe.obj"], cwd=root, check=True)
subprocess.run(["cl", "/nologo", "/W4", "/O2", "main.c", "observe.obj", "/Fe:observe.exe"], cwd=root, check=True)
output = subprocess.check_output([root / "observe.exe"], cwd=root, text=True, timeout=15)
rows = [dict(extra_bytes=int(a), before_raise_below_frame=int(b), resumed_below_frame=int(c))
        for a, b, c in csv.reader(io.StringIO(output)) if a]
assert [r["extra_bytes"] for r in rows] == [0, 16, 32, 48]
observed = dict(os="native Windows x64", exception="RaiseException", frame_register="RBP", rows=rows)
(root / "result.json").write_text(json.dumps(observed, indent=2) + "\n")
print(json.dumps(observed))
