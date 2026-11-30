from pathlib import Path
import hashlib, json, os, re, shutil, subprocess as sp, sys
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET

repo = Path("project").resolve()
bundle = Path(__file__).resolve().parent
out = Path("observations").resolve()
out.mkdir(exist_ok=True)
def call(*args):
    return sp.check_output(list(map(str,args)), text=True).strip()
def checksum(path):
    with path.open("rb") as fp:
        return hashlib.file_digest(fp, "sha256").hexdigest()
def observe(argv, env, cwd):
    p = sp.run(list(map(str,argv)), env=env, cwd=cwd, capture_output=True, timeout=60)
    return {"code":p.returncode & 0xffffffff, "out":p.stdout.decode(errors="replace"),
            "err":p.stderr.decode(errors="replace")}
def dump(name, value):
    (out / (name+".json")).write_text(json.dumps(value,indent=2),encoding="utf-8")
src = json.loads((bundle/"inputs.json").read_bytes())
head = call("git","-C",repo,"rev-parse","HEAD")
fork = call("git","-C",repo,"rev-parse","HEAD:third_party/llvm-project")
assert (head,fork)==(src["head"],src["fork"])
envs={"ordinary":dict(os.environ),"empty":{**os.environ,"PATH":"/neverd-no-external-tools"},
      "web":{"PATH":"/neverd-no-external-tools"}}
def quick():
    # Compile the actual post-build command from the project in both layouts.
    text=(repo/"lib/sdk/CMakeLists.txt").read_text()
    start=text.index('    if(WIN32 AND _neverd_python_type STREQUAL "SHARED_LIBRARY")')
    end=text.index('    endif()',start)+len('    endif()')
    stage=text[start:end].strip()
    assert stage==(bundle/"stage.cmake").read_text().strip()
    rows={}
    with TemporaryDirectory(prefix="neverd python dll ") as work:
        work=Path(work); mini=work/"src";mini.mkdir()
        for name in ["probe.c","main.c","stage.cmake"]:
            shutil.copyfile(bundle/name,mini/name)
        shutil.copyfile(bundle/"probe-cmake.txt",mini/"CMakeLists.txt")
        for mode in ["OFF","ON"]:
            build=work/mode
            call("cmake","-S",mini,"-B",build,"-G","Ninja","-DCMAKE_C_COMPILER=cl",
                 "-DCMAKE_BUILD_TYPE=Release","-DPython3_EXECUTABLE="+sys.executable,"-DSTAGE="+mode)
            call("cmake","--build",build)
            selected,where=map(Path,(build/"selected-Release.txt").read_text().splitlines())
            staged=where/selected.name
            results={key:{kind:observe([where/"probe.exe",*(["embed"] if kind=="embed" else [])],env,work)
                          for kind in ["version","embed"]} for key,env in envs.items()}
            rows[mode]={"selected":str(selected),"selected_sha":checksum(selected),
                        "staged":checksum(staged) if staged.exists() else None,"observations":results}
            if mode=="ON" and results["ordinary"]["embed"]["code"]:
                # Explicitly test Python's standard venv discovery if DLL-only deployment broke imports.
                (where/"pyvenv.cfg").write_text("home = "+str(Path(sys.executable).parent)+"\n",encoding="utf-8")
                rows[mode]["venv"]={key:observe([where/"probe.exe","embed"],env,work) for key,env in envs.items()}
        dump("loader-probe",dict(head=head,fork=fork,python=sys.version,rows=rows))
        assert rows["OFF"]["staged"] is None and rows["ON"]["staged"]==rows["ON"]["selected_sha"]
        assert rows["OFF"]["observations"]["ordinary"]["embed"]["code"]==0
        assert rows["OFF"]["observations"]["empty"]["version"]["code"]==0xc0000135
        after=rows["ON"]["observations"]
        assert all(after[k]["version"]["code"]==0 for k in envs)
        assert after["ordinary"]["embed"]["code"]==0, after["ordinary"]["embed"]
def project():
    build=repo/"build-web-runtime"; bin=build/"bin"
    dll=next(bin.glob("python3??.dll"))
    original=Path(sys.base_prefix)/dll.name
    cli=bin/"neverd.exe"
    with TemporaryDirectory(prefix="neverd startup ") as work:
        versions={key:observe([cli,"--version"],env,work) for key,env in envs.items()}
    source_tests={}
    for name,file,cls in [("NeverDPythonPluginTests","PythonPluginTests.cpp","PythonPluginTest"),
                          ("NeverDPythonRuntimeTests","PythonRuntimeTests.cpp","PythonRuntimeTest")]:
        body=(repo/"unittests/plugin"/file).read_text()
        source_tests[name]=[cls+"."+n for n in re.findall(r"TEST_F\("+cls+r",\s*(\w+)\s*\)",body)]
    assert list(map(len,source_tests.values()))==[3,7]
    results={}
    for name,names in {**src["cases"],**source_tests}.items():
        exe=bin/(name+".exe"); xml=out/(name+".xml"); log=out/(name+".log")
        with log.open("wb") as stream:
            comp=sp.run([exe,"--gtest_filter="+":".join(names),"--gtest_output=xml:"+str(xml)],cwd=build,
                        stdout=stream,stderr=sp.STDOUT,timeout=1800)
        cases={t.get("classname")+"."+t.get("name"):
               "failed" if t.find("failure") is not None or t.find("error") is not None else
               "skipped" if t.get("status")!="run" or t.find("skipped") is not None else "passed"
               for t in ET.parse(xml).iter("testcase")} if xml.is_file() else {}
        results[name]=dict(requested=names,code=comp.returncode,tests=cases,
                           exe=checksum(exe),log=checksum(log),xml=checksum(xml) if xml.exists() else None)
    receipt=build/"neverd-build-receipt.json"
    assert json.loads(receipt.read_bytes())["status"]=="success"
    dump("project",dict(head=head,fork=fork,dll=checksum(dll),original=checksum(original),
                          sdk=checksum(bin/"neverd.dll"),cli=checksum(cli),versions=versions,
                          receipt=checksum(receipt),results=results))
    assert checksum(dll)==checksum(original)
    assert all(x["code"]==0 and x["out"].strip() for x in versions.values()),versions
    for rec in results.values():
        assert set(rec["requested"])==set(rec["tests"]) and rec["code"]==0 and set(rec["tests"].values())=={"passed"},rec
if __name__=="__main__":
    {"quick":quick,"project":project}[sys.argv[1]]()
