#!/usr/bin/env python3
"""Rebuild x64 guest images from both archived NeverD C projections."""
import argparse
import hashlib
import json
import lzma
from pathlib import Path
import shutil
import subprocess

from mapped_inputs import load_verifier, select_mapped_input

HERE = Path(__file__).resolve().parent
NEVERD = "e0584f30c4e03a52d8305390ffee22e9d4624ab1"
NEVERC = "5a70f355ef14d30454128ff29b867044f7b9c583"
LLVM = "93a7e578d2b105139e938d1da8b502d0689a25a0"


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def require_equal(actual, expected, label):
    if actual != expected:
        raise ValueError(f"{label}: expected {expected!r}, got {actual!r}")


def write_guest_inputs(verifier_path, export, group, variant):
    verifier = load_verifier(verifier_path)
    if variant == "mapped":
        select_mapped_input(verifier)
    options = argparse.Namespace(baseline=False, neverd_source=None, neverd_continuation=export)
    code, contexts = verifier.source(options, False)
    require_equal(contexts, 50, "guest contexts")
    group.mkdir()
    assembly = group / "boot.s"
    assembly.write_text(verifier.boot(64))
    boot = group / "boot.o"
    subprocess.run(["clang", "--target=x86_64-unknown-linux-gnu", "-c", assembly, "-o", boot],
                   check=True)
    return code, boot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("neverc-source", "compiler", "compiler-receipt", "llvm-buildinfo",
                 "backend", "work", "guests"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    compiler = args.compiler.resolve()
    backend = args.backend.resolve()
    source = args.neverc_source.resolve()
    verifier = source / "tests/neverc/X86/verify_vmrun_context.py"
    cc = json.loads(args.compiler_receipt.read_text())
    require_equal(subprocess.check_output(["git", "-C", source, "rev-parse", "HEAD"],
                                         text=True).strip(), NEVERC, "NeverC checkout")
    require_equal(cc["source_commit"], NEVERC, "NeverC receipt")
    require_equal(digest(compiler), cc["binary_sha256"], "x64 compiler")
    require_equal(cc["generated_library_pointer_bytes"], 8, "compiled pointer size")
    buildinfo = dict(line.split(": ", 1) for line in args.llvm_buildinfo.read_text().splitlines()
                     if ": " in line)
    require_equal(buildinfo["llvm_commit"], LLVM, "LLVM SDK")
    catalog = json.loads((HERE / "fixtures/manifest.json").read_text())
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    guests = args.guests.resolve()
    shutil.copytree(HERE / "fixtures", guests)
    rows = []
    for route in ("high", "llvm"):
        export = work / (route + ".c")
        export.write_bytes(lzma.decompress((HERE / "sdk/exports" / (route + ".c.xz")).read_bytes()))
        for variant in ("mapped", "tagged"):
            group = work / (variant + "-" + route)
            code, boot = write_guest_inputs(verifier, export, group, variant)
            for level in ("O0", "O2"):
                ref, = [g for g in catalog["guests"]
                        if (g["route"], g["vmcb_input"], g["optimization"]) == (route, variant, level)]
                require_equal(digest(export), ref["source_sha256"], f"{group.name} NeverD C")
                stem = group / ("guest-64-" + level)
                src = stem.with_suffix(".c")
                src.write_text(code)
                ir = stem.with_suffix(".ll")
                obj = stem.with_suffix(".sdk.o")
                elf = stem.with_suffix(".sdk.elf")
                image = guests / ref["image"]
                subprocess.run([compiler, "--target=x86_64-unknown-linux-gnu", "-" + level,
                                "-ffreestanding", "-fno-stack-protector", "-fno-pic", "-fno-pie",
                                "-fno-lto", "-mno-red-zone", "-mno-sse", "-mno-sse2", "-mno-mmx",
                                "-Werror", "-fno-builtin-mimalloc", "-fno-strict-aliasing",
                                "-S", "-emit-llvm", src, "-o", ir], check=True)
                subprocess.run([backend, ir, obj, level], check=True)
                require_equal(digest(obj), ref["object_sha256"], f"{group.name} {level} object")
                subprocess.run(["ld.lld", "-m", "elf_x86_64", "-T", HERE / "sdk/guest.ld",
                                boot, obj, "-o", elf], check=True)
                subprocess.run(["objcopy", "-O", "elf32-i386", elf, image], check=True)
                require_equal(digest(image), ref["sha256"], ref["image"])
                if "source_elf" in ref:
                    require_equal(digest(elf), ref["source_elf_sha256"], ref["source_elf"])
                    shutil.copyfile(elf, guests / ref["source_elf"])
                rows.append(dict(route=route, input=variant, optimization=level,
                                 source_sha256=digest(export), ir_sha256=digest(ir),
                                 object_sha256=digest(obj), image_sha256=digest(image),
                                 elf_sha256=digest(elf)))
    report = dict(neverd=NEVERD, neverc=NEVERC, compiler_sha256=digest(compiler),
                  llvm=LLVM, sdk_buildinfo_sha256=digest(args.llvm_buildinfo),
                  fixture_catalog_sha256=digest(guests / "manifest.json"), guests=rows)
    (guests / "rebuild.json").write_text(json.dumps(report, indent=2) + "\n")
    print(f"Rebuilt {len(rows)} objects and KVM guest images", flush=True)


if __name__ == "__main__":
    main()
