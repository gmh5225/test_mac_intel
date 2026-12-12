from hashlib import sha256
import json
import platform
import shutil
import subprocess as sp

from dispatch_probe import variants
from public_clients import link
from public_samples import check_public


def group(root, work, source, build, library, ice, flags, save, config, cases):
    def git(*args):
        return sp.check_output(["git", "-C", source, *args], text=True).strip()

    read = lambda path: json.loads(path.read_bytes())
    specification = read(root / "source.json")
    save("cpu", json.loads(sp.check_output(["lscpu", "--json"], text=True)))
    assert git("write-tree") == specification["base"]["tree"] == specification["entry"]["from_tree"]
    patch = root / "entry.patch"
    assert sha256(patch.read_bytes()).hexdigest() == specification["entry"]["sha256"]
    git("apply", "--index", patch)
    assert git("write-tree") == specification["entry"]["tree"]
    sp.run(["cmake", "--build", build, "--target", "capstone_static",
            "capstone_x86_printer_access", "--parallel", "4"], check=True)
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wraps = ("X86_get_op_access", "X86_option", "X86_postprinter", "X86_scanNativeBatch",
             "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss",
             "X86_getInstructionAfterExtensions", "X86_get_insn_id", "cs_option")
    linker = [*flags, helper, *("-Wl,--wrap=" + name for name in wraps),
              "-Wl,--undefined=X86_disasmIterText",
              "-Wl,-T," + str(source / "arch/X86/X86PrinterAccess.ld")]
    link(root, work, source, library, linker, "input", save)
    shared = work / "input.so"
    sp.run(["clang", "-shared", "-fPIC", "-Wl,--whole-archive", library,
            "-Wl,--no-whole-archive", *linker, "-lm", "-o", shared], check=True)
    apis = variants(work / "api-input", "api-")
    for tag in apis["binary"]:
        shutil.copy2(work / ("api-" + tag), work / ("api-" + tag + "-copy"))
    exact = variants(shared, "client-")
    for tag in exact["binary"]:
        (work / ("client-" + tag)).rename(work / (tag + ".so"))
    save("machine", dict(api=apis, shared=exact))
    check_public(root, work, source, cases, save, platform.machine())
    save("complete", dict(complete=True, source=specification))
