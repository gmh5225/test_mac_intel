from pathlib import Path
import hashlib
import json
import subprocess

root = Path(__file__).resolve().parent
manifest = json.loads((root / "inputs.json").read_text())
digest = lambda source: hashlib.sha256(source.read_bytes()).hexdigest()
compiler = ["clang-cl", "--target=aarch64-pc-windows-msvc", "/nologo", "/O1"]
runner = root / "run.exe"
subprocess.run([*compiler, "/D_WIN32_WINNT=0x0A00", str(root / "run.c"), "iphlpapi.lib", "/Fe" + str(runner)], check=True)
evidence = []
for mode in ("tail", "consumes"):
    for route in ("original", "highc-selected", "highc-whole", "llvmc-selected", "llvmc-whole"):
        stem = f"{mode}-{route}"
        source, obj, dll = (root / (stem + ext) for ext in (".c", ".obj", ".dll"))
        # Git may use CRLF in the working tree of a Windows runner.
        sha = hashlib.sha256(source.read_bytes().replace(b"\r\n", b"\n")).hexdigest()
        assert sha == manifest["sources"][stem]
        subprocess.run(["clang-cl", "--target=aarch64-pc-windows-msvc", "/nologo", "/O1", "/GS-", "/c", str(source), "/Fo" + str(obj)], check=True)
        subprocess.run(["link", "/nologo", "/dll", "/noentry", "/nodefaultlib", "/machine:arm64", "/export:UseIcmpHandle", "/out:" + str(dll), str(obj), "iphlpapi.lib"], check=True)
        imports = subprocess.check_output(["dumpbin", "/imports", str(dll)], text=True)
        assert "iphlpapi.dll" in imports.lower() and "IcmpCloseHandle" in imports
        observed = json.loads(subprocess.check_output([runner, dll], text=True, timeout=30))
        assert (observed["process_machine"], observed["native_machine"]) == (0, 0xAA64)
        value = observed["result"]
        assert (value != 0) == (mode == "tail"), (stem, value)
        evidence.append(dict(form=mode, route=route, source_sha256=sha, dll_sha256=digest(dll), result=value))
report = dict(revision=manifest["revision"], process_machine=observed["process_machine"], native_machine=observed["native_machine"], cases=evidence)
(root / "result.json").write_text(json.dumps(report, indent=2) + "\n")
print(json.dumps(report, indent=2))
