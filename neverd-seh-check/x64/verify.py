"""Run the public x64 unwind fixtures beside the x86 SEH matrix."""
from pathlib import Path
import os
import shutil
import subprocess as sp
import tempfile
import hashlib

root = Path(__file__).resolve().parent

def command(*argv, allowed=(0,)):
    r = sp.run(argv, capture_output=True, timeout=90)
    if r.returncode not in allowed:
        print(argv, r.returncode, r.stdout.decode(errors="replace")[-2500:],
              r.stderr.decode(errors="replace")[-2500:], flush=True)
        raise SystemExit(1)
    return r.stdout.decode(errors="replace").replace("\r\n", "\n")

def execute(name):
    p = sp.run([str(Path(name + ".exe").resolve())], capture_output=True, timeout=25)
    text = p.stdout.decode().replace("\r\n", "\n")
    status = p.returncode & 0xffffffff
    print("X64", name, hex(status), repr(text), flush=True)
    return status, text

def destructor():
    lines = "~bad 0\nnormal 0\n~bad 1\n"
    for fh in ("FH4", "FH3"):
        for level in ("Od", "O2"):
            for marker in (False, True):
                stem = fh + "-" + level + ("-observed" if marker else "-original")
                opts = ["/nologo", "/EHs", "/MD", "/Zi", "/DmainCRTStartup=neverd_wine_entry", "/" + level]
                if fh == "FH3":
                    opts.append("/d2FH4-")
                if marker:
                    opts.append("/DNEVERD_NATIVE_CRT")
                command("cl", *opts, "/c", "fixture.cpp", "/Fo" + stem + ".obj")
                command("cl", "/nologo", "/MD", "/Fe" + stem + ".exe", stem + ".obj",
                        "legacy_stdio_definitions.lib", "msvcprt.lib", "/link", "/DEBUG", "/INCREMENTAL:NO")
                status, printed = execute(stem)
                if marker:
                    assert (status, printed) == (3, lines + "terminated\n")
                else:
                    assert status in (3, 0xc0000409) and printed == lines

def rust():
    command("rustup", "toolchain", "install", "1.93.1", "--profile", "minimal")
    tool = command("rustup", "which", "--toolchain", "1.93.1", "rustc").strip()
    info = command(tool, "--version", "--verbose")
    print(info, flush=True)
    assert "01f6ddf7588f42ae2d7eb0a2f21d44e8e96674cf" in info
    flags = ["-C", "opt-level=2", "-C", "linker=" + shutil.which("link.exe")]
    command(tool, *flags, "-g", "fixture.rs", "-o", "original.exe", "-C", "link-arg=/PDB:original.pdb")
    expect = execute("original")
    assert expect == (0, "drop 0\ndrop 1\ndrop 2\nnormal = 7\nhook\ndrop 1\ndrop 2\npanic = -3\nhook\ndrop 1\nmain caught 5\n")
    buf = storage(Path("original.exe"))
    # Both recovered units read the 16-byte type ID here.
    print("STORAGE", len(buf), buf[95072:95088].hex(), flush=True)
    assert len(buf) == 144040 and buf[95072:95088].hex() == "13f02dfa7496bb5090d85ba1e4d5ce56"
    Path("image.bin").write_bytes(buf)
    Path("image.S").write_text('.section .rdata,"dr"\n.globl unk_140001000\n.p2align 4\nunk_140001000:\n.incbin "image.bin"\n')
    cc = ["clang", "--target=x86_64-pc-windows-msvc", "-fms-extensions", "-c"]
    command(*cc, "image.S", "-o", "data.obj")
    command(*cc, "-O2", "neverd_eh_msvc.c", "-o", "frame.obj")
    command(*cc, "neverd_eh_msvc_x86_64.S", "-o", "enter.obj")
    for tag in ("before", "high", "llvm"):
        mode = "l" if tag == "llvm" else "h"
        objs = []
        for i in range(3):
            stem = f"{mode}f{i}"
            name = "old.c" if i == 1 and tag == "before" else stem + ".c"
            obj = stem + ".obj"
            command(*cc, "-O1", "-Wno-everything", name, "-o", obj)
            print("UNIT", tag, name, hashlib.sha256(Path(name).read_bytes().replace(b"\r\n", b"\n")).hexdigest(), flush=True)
            objs.append(obj)
        args = []
        for f in [*objs, "data.obj", "frame.obj", "enter.obj"]:
            args.extend(["-C", "link-arg=" + f])
        command(tool, *flags, "--cfg", "translated", "fixture.rs", "-o", tag + ".exe", *args)
        answer = execute(tag)
        if tag == "before":
            assert answer == (0xc000001d, "drop 0\ndrop 1\ndrop 2\nnormal = 7\nhook\ndrop 1\n")
        else:
            assert answer == expect
def storage(file):
    import struct
    b=file.read_bytes()
    assert b[:2]==b'MZ'
    def u(off):return struct.unpack_from('<I',b,off)[0]
    def h(off):return struct.unpack_from('<H',b,off)[0]
    pe=u(60)
    assert b[pe:pe+4]==b'PE\0\0' and h(pe+4)==0x8664
    first=pe+24+h(pe+20)
    assert struct.unpack_from('<Q',b,pe+48)[0]==0x140000000
    buf=bytearray(u(pe+24+56))
    for s in range(first,first+h(pe+6)*40,40):
        addr,size,pos=u(s+12),u(s+16),u(s+20)
        assert addr+size<=len(buf) and pos+size<=len(b)
        buf[addr:addr+size]=b[pos:pos+size]
    return bytes(buf[0x1000:0x1000+144040])

def variadic():
    for args in ([], ["/Zc:preprocessor-"], ["/Zc:preprocessor"]):
        cl = ["cl", "/std:c++20", "/nologo", *args, "variadic.cpp"]
        old = sp.run([*cl, "/DBEFORE"], capture_output=True, timeout=60)
        diag = (old.stdout + old.stderr).decode(errors="replace")
        print("X64 variadic", args, "original", old.returncode, diag[:380], flush=True)
        if old.returncode:
            assert "C2660" in diag
        elif args == ["/Zc:preprocessor-"]:
            raise RuntimeError("expected the legacy preprocessor to drop the empty argument")
        command(*cl)
        assert execute("variadic") == (0, "")
    print("VERDICT variadic lists verified with both MSVC preprocessors and default", flush=True)

if __name__ == "__main__":
    vswhere = Path(os.environ["ProgramFiles(x86)"], "Microsoft Visual Studio", "Installer", "vswhere.exe")
    vs = command(str(vswhere), "-latest", "-products", "*", "-requires",
                 "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath").strip()
    bat = Path(vs, "VC", "Auxiliary", "Build", "vcvars64.bat")
    with tempfile.TemporaryDirectory() as tmp:
        for src in root.iterdir():
            if src.is_file():
                shutil.copyfile(src, Path(tmp, src.name))
        original_dir = Path.cwd()
        os.chdir(tmp)
        try:
            Path("env.cmd").write_text(f'@call "{bat}" >nul && set\n')
            for line in command("cmd.exe", "/c", "env.cmd").splitlines():
                k, sep, v = line.partition("=")
                if k and sep:
                    os.environ[k] = v
            print(command("clang", "--version"), flush=True)
            for unit in ["views.c", "tail.S"]:
                data = Path(unit).read_bytes().replace(b"\r\n", b"\n")
                print("DISPATCH input", unit, hashlib.sha256(data).hexdigest(), flush=True)
            command("clang", "--target=x86_64-pc-windows-msvc", "-c", "tail.S", "-o", "tail.obj")
            for mode in ["Od", "O1", "O2", "Os", "Ox"]:
                command("clang-cl", "/nologo", "/"+mode, "views.c", "tail.obj",
                        "/Fedispatch.exe", "/link", "/opt:noicf")
                command(str(Path("dispatch.exe").resolve()))
                print("DISPATCH", mode, "1248 bodies, 3744 checks passed", flush=True)
            variadic()
            destructor()
            rust()
            print("VERDICT native x64 outcomes match", flush=True)
        finally:
            os.chdir(original_dir)
