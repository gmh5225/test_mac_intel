"""Run a mixed MIPS16 C++ exception with the system and fork unwinders."""
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile


def run(*args):
    return subprocess.check_output(list(map(str, args)), text=True).strip()


def main():
    root = Path.cwd()
    clang = root / "build-mips16/bin/clang"
    runtime = root / "libunwind"
    revision = run("git", "rev-parse", "HEAD")
    target = ["--target=mipsel-linux-gnu", "-march=mips32r2", "-mabi=32",
              "-O2", "-fPIC", "-fno-optimize-sibling-calls", "-funwind-tables",
              "-isystem", "/usr/mipsel-linux-gnu/include", "-I", runtime / "include"]
    test = runtime / "test/mips16_personality_ip.pass.cpp"
    files = {"libunwind.cpp": ["-std=c++17", "-fno-exceptions", "-fno-rtti",
                               "-fno-threadsafe-statics", "-fno-use-cxa-atexit"],
             "UnwindLevel1.c": [], "UnwindLevel1-gcc-ext.c": [],
             "UnwindRegistersSave.S": [], "UnwindRegistersRestore.S": []}
    results = {}
    with tempfile.TemporaryDirectory(prefix="mips-exception-") as directory:
        build = Path(directory)
        case = build / "case.o"
        run(clang, *target, "-mlong-calls", "-fexceptions", "-std=c++17",
            "-c", test, "-o", case)
        objects = []
        for name, flags in files.items():
            obj = build / (name + ".o")
            run(clang, *target, "-D_GNU_SOURCE", "-D_LIBUNWIND_IS_NATIVE_ONLY",
                "-DNDEBUG", *flags, "-c", runtime / "src" / name, "-o", obj)
            objects.append(obj)
        for provider, inputs in [("gnu", []), ("fork", objects)]:
            exe = build / (provider + ".elf")
            link_map = build / (provider + ".map")
            run("mipsel-linux-gnu-g++", "-static", "-Wl,--eh-frame-hdr",
                "-Wl,-Map," + str(link_map), case, *inputs, "-o", exe)
            expected = ("libgcc_eh.a(unwind-dw2.o)" if provider == "gnu"
                        else str(build / "UnwindLevel1.c.o"))
            assert expected in link_map.read_text()
            subprocess.run(["qemu-mipsel", "-cpu", "74Kf", exe], check=True, timeout=40)
            results[provider] = hashlib.sha256(exe.read_bytes()).hexdigest()
    report = {"source": revision, "clang": run(clang, "--version").splitlines()[0],
              "gcc": run("mipsel-linux-gnu-g++", "-dumpfullversion"), "executables": results}
    (root / "mips16-evidence/mixed-exception.json").write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    main()
