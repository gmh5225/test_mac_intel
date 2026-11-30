"""Run each exact set of original Google Test registrations and keep raw exit status and XML."""
from pathlib import Path
from xml.etree import ElementTree
import hashlib
import json
import os
import subprocess
import sys

phase=sys.argv[1]
config=json.loads(Path(__file__).with_name("selection.json").read_bytes())
project=Path("project").resolve()
out=Path("observations",phase).resolve();out.mkdir(parents=True,exist_ok=True)
def git(*args):return subprocess.check_output(["git","-C",project,*args],text=True).strip()
def sha(path):
    with path.open("rb") as stream:return hashlib.file_digest(stream,"sha256").hexdigest()
assert git("rev-parse","HEAD")==config["head"]==os.environ["NEW_PROJECT"]
assert git("rev-parse","HEAD:third_party/llvm-project")==config["llvm"]
verified={}
problem=False
for target in config["sets"][phase]:
    names=config["groups"][target];binary=project/"build-ci/bin"/(target+".exe")
    log=out/(target+".log");xml=out/(target+".xml")
    with log.open("wb") as stream:
        cp=subprocess.run([binary,"--gtest_filter="+":".join(names),"--gtest_output=xml:"+str(xml)],
                          cwd=binary.parent,stdout=stream,stderr=subprocess.STDOUT,timeout=1500)
    statuses={}
    if xml.is_file():
        for case in ElementTree.parse(xml).iter("testcase"):
            n=case.get("classname")+"."+case.get("name")
            assert n not in statuses
            statuses[n]=("failed" if case.find("failure") is not None or case.find("error") is not None
                         else "skipped" if case.find("skipped") is not None or case.get("status")!="run" else "passed")
    verified[target]=dict(requested=names,tests=statuses,code=cp.returncode,exe=sha(binary),
                          xml=sha(xml) if xml.is_file() else None,log=sha(log))
    problem |= set(names)!=set(statuses) or set(statuses.values())!={"passed"} or cp.returncode!=0
    (out/"observations.json").write_text(json.dumps(dict(head=config["head"],llvm=config["llvm"],phase=phase,groups=verified),indent=2)+"\n")
    print(target,len(statuses),[n for n,s in statuses.items() if s!="passed"],cp.returncode,flush=True)
sys.exit(int(problem))
