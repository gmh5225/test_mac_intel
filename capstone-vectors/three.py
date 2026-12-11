import hashlib
import json
import platform
import shutil
import subprocess as sp

from branch_probe import make_variants
from public_clients import link
from public_samples import check_public


def group(root, work, source, build, library, ice, flags, save, config, cases):
    def git(*args):
        return sp.check_output(["git", "-C", source, *args], text=True).strip()

    read = lambda path: json.loads(path.read_bytes())
    variants = read(root / "source.json")
    save("cpu", json.loads(sp.check_output(["lscpu", "--json"], text=True)))
    assert git("write-tree") == variants["base"]["tree"] == variants["entry"]["from_tree"]
    patch = root / "entry.patch"
    assert hashlib.sha256(patch.read_bytes()).hexdigest() == variants["entry"]["sha256"]
    git("apply", "--index", patch)
    assert git("write-tree") == variants["entry"]["tree"]
    sp.run(["cmake", "--build", build, "--target", "capstone_static",
            "capstone_x86_printer_access", "--parallel", "4"], check=True)
    stubs = work / "stubs.o"
    sp.run(["clang", "-c", root / "stubs.S", "-o", stubs], check=True)
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wraps = ["X86_get_op_access", "X86_option", "X86_postprinter", "X86_scanNativeBatch",
             "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss",
             "X86_getInstructionAfterExtensions", "X86_get_insn_id", "cs_option"]
    linker = [*flags, stubs, helper, *("-Wl,--wrap=" + name for name in wraps),
              "-Wl,--undefined=X86_decodePublicTextProfile",
              "-Wl,-T," + str(source / "arch/X86/X86PrinterAccess.ld")]
    link(root, work, source, library, linker, "base", save)
    shared = work / "base.so"
    sp.run(["clang", "-shared", "-fPIC", "-Wl,--whole-archive", library,
            "-Wl,--no-whole-archive", *linker, "-lm", "-o", shared], check=True)
    apis = make_variants(work / "api-base",
                         lambda path: shutil.copy2(path, path.with_name(path.name + "-copy")))

    def exact_outputs(path):
        original = shared.name + "-"
        assert path.name.startswith(original)
        path.rename(shared.with_name(path.name.removeprefix(original) + ".so"))

    exact = make_variants(shared, exact_outputs)
    save("machine", dict(api=apis, shared=exact))
    check_public(root, work, source, cases, save, platform.machine())
    save("complete", dict(complete=True, source=variants))
