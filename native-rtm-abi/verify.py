from pathlib import Path
import hashlib
import json
import os
import subprocess
import sys
import urllib.request

ROOT = Path(__file__).resolve().parent
target = sys.argv[1]
IDENTITIES = {
    "x64": ("F0E0849631000", "d03c030888729d742de0b9fe1067a2529150b2f9d5d73ef1068587580b512eef", 0x8664),
    "arm64": ("B10CABB561000", "2976f8502bed5d01d3de9126e73bd2fd296154ceccd1d461ef9215aa6af29810", 0xAA64),
}
key, sha, machine = IDENTITIES[target]
dest = Path(os.environ["RUNNER_TEMP"]) / ("native-rtm-abi-" + target)
dest.mkdir(exist_ok=True)
url = f"https://msdl.microsoft.com/download/symbols/rtm.dll/{key}/rtm.dll"
with urllib.request.urlopen(url, timeout=45) as response:
    raw = response.read(2 * 1024 * 1024)
if hashlib.sha256(raw).hexdigest() != sha:
    raise ValueError("The downloaded Microsoft image has a different SHA-256")
dll = dest / "rtm.dll"
dll.write_bytes(raw)
exe = dest / "check.exe"
subprocess.run(["cl", "/nologo", "/O2", "/std:c11", "/W3", str(ROOT/"probe.c"), f"/Fe:{exe}"], cwd=dest, check=True)
observed = json.loads(subprocess.check_output([exe, dll], cwd=dest, text=True))
assert observed["native_machine"] == machine and len(observed["valid"]) == 2
log = {"arch": target, "url": url, "sha256": sha, "observed": observed}
Path("rtm-abi.json").write_text(json.dumps(log, indent=2) + "\n")
print(json.dumps(log, indent=2))
