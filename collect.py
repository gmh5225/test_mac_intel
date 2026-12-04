from pathlib import Path
import hashlib
import json
import os
import re
import subprocess
import tempfile
import urllib.request

SOURCE_URL = "https://raw.githubusercontent.com/wikimedia/wikipedia-ios/86e78a9e5766d89f3d4c44abe9efce30b950d4d4/WMF%20Framework/WMFBlocksKit.swift"
SOURCE_SHA = "f0969e1b8e4bf4bb6871aa1941d4c0201dc55c64232700f96beb6be49e69d521"
SYMBOL = "$sSTsE6reduceyqd__qd___qd__qd___7ElementQztKXEtKlFSo7NSArrayC_ypSgTg508$syXlSgyE27AAIeyByya_ypSgypABIegnnr_TRyXlSgyXlAHIeyByya_Tf1nncn_nTm"

def matching_names(text):
    return [name for name in re.findall(r'^define [^\n]*?@"([^"]+)"\(',text,re.M)
            if "6reduce" in name or "10wmf_reduce" in name]

def main():
    out=Path("compiler-evidence").resolve()
    out.mkdir()
    state={"source_url":SOURCE_URL,"source_sha256":SOURCE_SHA,"original_symbol":SYMBOL,
           "commands":[],"profiles":{},"original_execution":False}
    def run(argv,env=None):
        args=list(map(str,argv))
        r=subprocess.run(args,capture_output=True,text=True,env=env)
        state["commands"].append({"args":args,"code":r.returncode,"stdout":r.stdout,"stderr":r.stderr})
        r.check_returncode()
        return r.stdout.strip()
    try:
        root=Path("/Applications")
        preferred=root/"Xcode_26.5.app"
        installed=sorted(root.glob("Xcode*.app"))
        state["installed"]=[p.name for p in installed]
        options=[preferred]+[p for p in installed if p!=preferred]
        selected=None
        for app in options:
            developer=app/"Contents/Developer"
            if not developer.is_dir():
                continue
            env=dict(os.environ,DEVELOPER_DIR=str(developer))
            p=subprocess.run(["xcrun","--sdk","iphonesimulator","--show-sdk-version"],env=env,capture_output=True,text=True)
            if p.returncode==0 and p.stdout.strip()=="26.5":
                selected=env
                break
        if selected is None:
            raise RuntimeError("No installed Xcode has the original iOS Simulator 26.5 SDK")
        state["xcode"]=run(["xcodebuild","-version"],selected)
        state["swift"]=run(["xcrun","swiftc","--version"],selected)
        sim=run(["xcrun","--sdk","iphonesimulator","--show-sdk-path"],selected)
        mac=run(["xcrun","--sdk","macosx","--show-sdk-path"],selected)
        with urllib.request.urlopen(SOURCE_URL,timeout=35) as f:
            data=f.read()
        if hashlib.sha256(data).hexdigest()!=SOURCE_SHA:
            raise ValueError("Upstream source digest mismatch")
        source=out/"WMFBlocksKit.swift"
        source.write_bytes(data)
        profile=["-profile-generate","-profile-coverage-mapping"]
        modes={"speed-profile":["-O",*profile],"size-profile":["-Osize",*profile],
               "speed-testing":["-O",*profile,"-enable-testing"],"speed-plain":["-O"],"size-plain":["-Osize"]}
        with tempfile.TemporaryDirectory() as cache:
            def collect(target,sdk,mode,flags):
                label=target+"-"+mode
                common=["xcrun","swiftc",*flags,"-swift-version","5","-parse-as-library","-module-name","WMF",
                        "-sdk",sdk,"-target",target,"-module-cache-path",cache,source]
                ir=out/(label+".ll")
                run(common+["-emit-ir","-o",ir],selected)
                declarations=matching_names(ir.read_text())
                if not declarations:
                    raise ValueError("No reduce method in "+label)
                exact=SYMBOL in declarations
                row={"exact":exact,"declarations":declarations,"files":{ir.name:hashlib.sha256(ir.read_bytes()).hexdigest()}}
                state["profiles"][label]=row
                if exact or mode=="speed-profile":
                    for ext,flag in [("sil","-emit-sil"),("s","-S")]:
                        dest=out/(label+"."+ext);run(common+[flag,"-o",dest],selected)
                        row["files"][dest.name]=hashlib.sha256(dest.read_bytes()).hexdigest()
                return exact
            target="arm64-apple-ios17.6-simulator"
            best=None
            for mode,flags in modes.items():
                if collect(target,sim,mode,flags) and best is None:best=mode
            selected_mode=best or "speed-profile"
            for other,sdk in [("x86_64-apple-ios17.6-simulator",sim),
                              ("arm64-apple-macosx14.0",mac),("x86_64-apple-macosx14.0",mac),
                              ("arm64-apple-ios18.0-macabi",mac),("x86_64-apple-ios18.0-macabi",mac)]:
                collect(other,sdk,selected_mode,modes[selected_mode])
        state["matched_profiles"]=[k for k,v in state["profiles"].items() if v["exact"]]
        state["complete"]=True
    finally:
        (out/"manifest.json").write_text(json.dumps(state,indent=2)+"\n")

if __name__=="__main__":
    main()
