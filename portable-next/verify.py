from pathlib import Path
import hashlib
import json
import os
import platform
import subprocess as sp
import tempfile

p = Path(__file__).resolve().parent
root = p.parent
src = root / "source"
evidence = root / "evidence"
evidence.mkdir(exist_ok=True)
meta = json.loads((p / "source.json").read_bytes())
isa = platform.machine()
assert isa in ("aarch64", "x86_64")
active = "arm" if isa == "aarch64" else "x86"
sha = lambda b: hashlib.sha256(b).hexdigest()
get = lambda *cmd: sp.check_output(cmd, text=True).strip()
def run(*args):
    sp.run(args, check=True)
def save(name, value):
    (evidence / (name + ".json")).write_text(json.dumps(value, indent=2) + "\n")
assert get("git", "-C", src, "rev-parse", "HEAD") == meta["base"]["commit"]
result = {}
with tempfile.TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as work:
    w = Path(work)
    build = w / "build"
    (w / "CMakeLists.txt").write_text(
        "cmake_minimum_required(VERSION 3.22)\nproject(layout_probe C CXX)\n"
        "enable_testing()\n"
        'add_subdirectory("' + str(src) + '" capstone)\n'
        "add_executable(link_probe probe.c)\n"
        "target_link_libraries(link_probe PRIVATE capstone_static m)\n"
        'target_include_directories(link_probe PRIVATE "' + str(src) + '")\n' 
    )
    (w / "probe.c").write_bytes((p / "probe.c").read_bytes())
    try:
        for stage in ("base", "isolated", "arithmetic", "record"):
            node = meta[stage]
            run("git", "-C", src, "read-tree", "--reset", "-u", "HEAD")
            patch = p / (stage + ".patch")
            assert sha(patch.read_bytes()) == node["sha256"]
            if patch.stat().st_size:
                run("git", "-C", src, "apply", "--index", patch)
            assert get("git", "-C", src, "write-tree") == node["tree"]
            flags = ["-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++",
                     "-DCAPSTONE_BUILD_STATIC_LIBS=ON", "-DCAPSTONE_BUILD_SHARED_LIBS=OFF",
                     "-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF", "-DCAPSTONE_BUILD_CSTOOL=OFF",
                     "-DCAPSTONE_BUILD_LEGACY_TESTS=OFF", "-DCAPSTONE_BUILD_CSTEST=ON"]
            flags += [f"-DCAPSTONE_{arch}_SUPPORT=ON" for arch in ("ARM", "AARCH64", "MIPS", "PPC", "X86", "RISCV")]
            run("cmake", "-S", w, "-B", build, "-G", "Ninja", *flags)
            run("cmake", "--build", build, "--parallel", "4", "--target", "link_probe", "x86_simple_output")
            run("ctest", "--test-dir", build, "--no-tests=error", "--output-on-failure", "-R", "^unit_x86_simple_output$")
            exe = build / "link_probe"
            symbols = get("nm", "--defined-only", exe)
            assert " X86_decodeATT32Record" in symbols and " __wrap_X86_option" in symbols
            assert (" decodeATTExtra32" in symbols) == (active == "x86")
            assert (" __wrap_X86_scanNativeBatch" in symbols) == (active == "x86")
            assert (" X86_disasmIterATT64" in symbols) == (active == "x86")
            loads = ["".join(line.split()[6:-1]) for line in get("readelf", "-lW", exe).splitlines()
                     if line.strip().startswith("LOAD ")]
            assert loads and not any("W" in f and "E" in f for f in loads)
            library, = build.rglob("libcapstone.a")
            access, = build.rglob("libcapstone_x86_printer_access.a")
            rec = get(exe)
            sections={}
            for line in get("objdump","-h",exe).splitlines():
                columns=line.split()
                if len(columns)<7 or columns[1] not in (".text",".rodata",".data.rel.ro"):
                    continue
                name=columns[1]
                out=w/("section"+name)
                run("objcopy","--dump-section",name+"="+str(out),exe)
                sections[name]=dict(address=columns[3],size=columns[2],sha256=sha(out.read_bytes()))
                out.unlink()
            objects={name:sha(sp.check_output(["ar","p",str(library),name])) for name in get("ar","t",library).splitlines()}
            obj = w/'target-object.o'
            obj.write_bytes(sp.check_output(["ar","p",str(library),"X86ATTPlainEvexOutput.c.o"]))
            info = get("objdump","-h",obj)
            names = [line.split()[1] for line in info.splitlines() if len(line.split()) >= 7 and
                     line.split()[0].isdigit() and line.split()[1].startswith('.rodata')]
            pool = {}
            for name in names:
                raw = w/'constant-dump'
                run("objcopy","--dump-section",name+"="+str(raw),obj)
                pool[name] = dict(sha256=sha(raw.read_bytes()),bytes=raw.stat().st_size)
                raw.unlink()
            obj.unlink()
            result[stage] = dict(memory_output_constants=pool, executable=sha(exe.read_bytes()), archive=sha(library.read_bytes()),
                                 access=sha(access.read_bytes()), output=rec, loads=loads,sections=sections,objects=objects)
        assert len({z["output"] for z in result.values()})==1
        if isa=="aarch64":
            assert all(v==result["base"] for v in result.values())
        else:
            save("section-diagnostic", result)
            previous=result["isolated"]["objects"]
            changed=result["record"]["objects"]
            assert previous.keys()==changed.keys()
            assert {k for k in previous if previous[k]!=changed[k]}=={"X86ATTPlainEvexOutput.c.o"}
            assert changed==result["arithmetic"]["objects"]
            assert result["arithmetic"]["access"]==result["record"]["access"]
        save("complete", dict(complete=True, isa=isa, source=meta, result=result, tests=1))
    finally:
        bytes_to_remove = sum(f.stat().st_size for f in w.rglob("*") if f.is_file())
assert not w.exists()
save("cleanup", dict(removed=True, bytes=bytes_to_remove))

