from pathlib import Path
import hashlib
import json
import shutil
import subprocess
import sys
import tempfile

root = Path.cwd()
inputs = Path(__file__).resolve().parent
reports = root / "reports"
reports.mkdir()
control = json.loads((inputs / "inputs.def").read_text())
for name, expected in control["files"].items():
    if hashlib.sha256((inputs / name).read_bytes()).hexdigest() != expected:
        raise ValueError(name)
sys.path.insert(0, str(root / "model/neverd-cpta"))
from run import model_session

with tempfile.TemporaryDirectory() as parent, model_session(Path(parent), reports) as model:
    for source, destination in control["executions"].items():
        subprocess.run([sys.executable, str(inputs / "verify_arm64e_return_model.py"), "run",
                        "--model", str(model), "--guests", str(inputs / source),
                        "--output", str(reports / destination)], check=True)
for source in control["executions"]:
    shutil.copyfile(inputs / source / "guests.json", reports / control["manifests"][source])
shutil.copyfile(inputs / "inputs.def", reports / "inputs.json")
