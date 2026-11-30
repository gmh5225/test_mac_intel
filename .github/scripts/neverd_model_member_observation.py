"""Exercise the original package's public model scanner on a native Windows host."""
from pathlib import Path
import ast
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys

project = Path("project").resolve()
out = Path("observations").resolve()
out.mkdir(exist_ok=True)
role = sys.argv[1]
head = os.environ["BASE_PROJECT" if role == "parent" else "NEW_PROJECT"]
assert os.name == "nt" and role in ("parent", "candidate")
def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()
def git(*argv):
    return subprocess.check_output(["git", "-C", project, *argv], text=True).strip()
assert git("rev-parse", "HEAD") == head
assert git("rev-parse", "HEAD:third_party/llvm-project") == os.environ["LLVM_FORK"]
build = project / "build-model-observations"
bin = build / "bin"
cli, worker, library = [bin / n for n in ("neverd.exe", "neverd-worker.exe", "neverd.dll")]
for binary in [cli, worker, library]:
    assert binary.is_file(), binary
receipt = build / "neverd-build-receipt.json"
assert json.loads(receipt.read_bytes())["status"] == "success"
suite = project / "tools/neverd/tests/model_scan_test.py"
args = [sys.executable, "-Bu", str(suite), str(cli), str(worker), str(library), "-v"]
if role == "parent":
    args.append("ModelScan.test_checkpoint_instructions_archives_and_references")
log = out / (role + "-suite.log")
with log.open("wb") as file:
    status = subprocess.run(args, cwd=project, stdout=file, stderr=subprocess.STDOUT, timeout=600).returncode
text = log.read_text(encoding="utf-8", errors="replace")
(out / (role + "-build.json")).write_bytes(receipt.read_bytes())
programs = {f.name:sha(f) for f in [cli, worker, library]}
config = next((build / "CMakeFiles").glob("*/CMakeCXXCompiler.cmake")).read_text()
compiler = re.search(r'set\(CMAKE_CXX_COMPILER_ID "([^"]+)"\)', config)[1]
version = re.search(r'set\(CMAKE_CXX_COMPILER_VERSION "([^"]+)"\)', config)[1]
assert compiler == "MSVC"
record = dict(head=head, llvm=os.environ["LLVM_FORK"], compiler=compiler, version=version, binaries=programs, receipt=sha(receipt), suite=sha(suite), status=status, log=sha(log))
# Record what the same CLI needs to start under the minimal environment used
# by the original web SDK tests. These observations do not decide model-scan success.
where = shutil.which("dumpbin")
if where:
    for f in (cli,library):
        with (out/(role+"-"+f.name+"-imports.txt")).open("wb") as stream:
            subprocess.run([where,"/NOLOGO","/DEPENDENTS",f],stdout=stream,stderr=subprocess.STDOUT,check=True)
startup = {}
for label, path in [("ordinary",os.environ["PATH"]),("empty",""),("python",str(Path(sys.executable).parent))]:
    env = dict(os.environ, PATH=path)
    proc = subprocess.run([cli,"--version"],cwd=out,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30)
    startup[label] = {"return": proc.returncode & 0xffffffff, "stdout_bytes": len(proc.stdout), "stderr_bytes": len(proc.stderr)}
record["startup"] = startup
if role == "parent":
    record["reproduced"] = status == 1 and "local/ops.py" in text and re.search(r"local\\+ops[.]py", text) is not None and "AssertionError:" in text
else:
    cases = [n.name for n in ast.walk(ast.parse(suite.read_bytes())) if isinstance(n,ast.FunctionDef) and n.name.startswith("test_")]
    record["cases"] = cases
    record["passed"] = status == 0 and re.search(r"Ran "+str(len(cases))+r" tests? in",text) is not None and text.strip().endswith("OK")
file = out/(role+".json")
file.write_text(json.dumps(record,indent=2)+"\n",encoding="utf-8")
print(json.dumps(record),flush=True)
assert record.get("reproduced",record.get("passed")), text[-4500:]
