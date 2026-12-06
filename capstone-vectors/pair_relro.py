from pathlib import Path
import hashlib
import io
import json
import math
import os
import platform
import random
import subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from layout import image_tail
from profile_corpus import deb_binary
from public_clients import link

def measure(r,w,base,build,lib,save):
    rd=lambda f:json.loads(f.read_bytes())
    get=lambda *args:sp.check_output(args,text=True).strip()
    run=lambda *args:sp.run(args,check=True)
    digest=lambda data:hashlib.sha256(data).hexdigest()
    stages=rd(r/"source.json")
    assert list(stages)==["base","slot","entry"]
    isa=platform.machine()
    assert isa=="x86_64"
    save("cpu",json.loads(get("lscpu","--json")))
    layout={}
    for tag,node in stages.items():
        patch=r/(tag+".patch")
        assert digest(patch.read_bytes())==node["sha256"]
        assert get("git","-C",base,"write-tree")==node["from_tree"]
        if patch.stat().st_size:
            run("git","-C",base,"apply","--index",patch)
        assert get("git","-C",base,"write-tree")==node["tree"]
        run("cmake","--build",build,"--target","capstone_static","capstone_x86_printer_access","--parallel","4")
        helper,=build.rglob("libcapstone_x86_printer_access.a")
        archive=digest(lib.read_bytes())
        if tag=="base":
            baseline_archive=archive
        elif tag=="slot":
            assert archive==baseline_archive
        flags=["-lpthread","-lm","-ldl","-no-pie",helper,"-Wl,--wrap=X86_get_op_access",
               "-Wl,-T,"+str(base/"arch/X86/X86PrinterAccess.ld"),
               "-Wl,--wrap=X86_option","-Wl,--wrap=X86_postprinter"]
        link(r,w,base,lib,flags,tag,save)
        run("clang","-shared","-fPIC","-I",base/"include",r/"bridge.c",
            "-Wl,--whole-archive",lib,"-Wl,--no-whole-archive",*flags[:3],*flags[4:],"-o",w/(tag+".so"))
        layout[tag]=image_tail(w/("api-"+tag))
        layout[tag]["archive"]=archive
    save("placement",layout)
    ref=rd(r/"previous-inputs.json")
    fixtures={}
    verifier=w/"foreign-check"
    run("clang++","-std=c++17","-O2","-I",base/"include",r/"foreign-records.cpp","-ldl","-o",verifier)
    for item in rd(r/"training.json"):
        arch=item["arch"]
        if arch not in ("arm64","mips64el","ppc64el","riscv64"):
            continue
        package=w/(arch+".deb")
        run("curl","-fsSL","--retry","4","--retry-all-errors","--max-time","160",item["url"],"-o",package)
        assert digest(package.read_bytes())==item["package_sha256"]==ref[arch]["package"]
        for command in (("ls","cat") if arch in ("ppc64el","riscv64") else ("ls",)):
            binary=deb_binary(package,command)
            text=ELFFile(io.BytesIO(binary)).get_section_by_name(".text")
            code=text.data()
            if command=="ls":
                assert digest(binary)==ref[arch]["binary"] and digest(code)==ref[arch]["text"]
            key=arch+"-"+command
            file=w/(key+".text")
            file.write_bytes(code)
            records={tag:list(map(int,get(verifier,w/"base.so",w/(tag+".so"),file,arch).split())) for tag in ("slot","entry")}
            assert records["slot"]==records["entry"] and len(records["slot"])==3 and min(records["slot"])>0
            fixtures[key]=(file,arch,text["sh_addr"],records)
        package.unlink()
    save("records",{k:rec for k,(_,_,_,rec) in fixtures.items()})
    from profile_shared import profile
    profile(w,stages,fixtures,save)
    save("complete",dict(complete=True,isa=isa,source=stages,cases=["ppc64el-ls","mips64el-ls"]))
