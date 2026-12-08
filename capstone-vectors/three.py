import hashlib
import json
import math
import os
import random
import shutil
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    def run(*args):
        sp.run(args, check=True)

    def get(*args):
        return sp.check_output(args, text=True).strip()

    read = lambda p: json.loads(p.read_bytes())
    source = read(r / "source.json")
    assert tuple(source) == ("base",)
    assert get("git", "-C", base, "write-tree") == source["base"]["tree"]
    save("cpu", json.loads(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    selected = {k: (blas | vlc)[k] for k in
                ("openblas-i386-nehalem", "vlc-avcodec-avx2", "vlc-x264-sse2")}
    selected["libmvec-amd64"] = cases["libmvec-amd64/0"][1:]
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    run("cmake", "--build", build, "--parallel", "4", "--target", "capstone_x86_printer_access")
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wrappers = ["-Wl,--wrap=" + n for n in
                ("X86_get_op_access", "X86_option", "X86_postprinter", "X86_scanNativeBatch",
                 "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss")]
    wrappers += ["-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    short = w / "intel-base"
    longer = w / "intel-base-copy"
    active = w / "active-bench-executable"
    run("clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include",
        r / "intel-driver.cpp", lib, *flags, helper, *wrappers, "-o", short)
    shutil.copy2(short, longer)
    assert hashlib.sha256(short.read_bytes()).digest() == hashlib.sha256(longer.read_bytes()).digest()
    timing = {}
    for name, (buf, index, bits) in selected.items():
        for mode in (1, 2):
            rng = random.Random(name + str(mode) + os.environ["GITHUB_RUN_ID"] + os.environ["RUNNER_NAME"])
            labels = ["short", "long", "active-one", "active-two"]

            def play(label, reps):
                exe = short if label in ("short", "active-one") else longer
                if label.startswith("active-"):
                    active.unlink(missing_ok=True)
                    os.link(exe, active)
                    exe = active
                value = list(map(int, get("setarch", "x86_64", "-R", exe, "private",
                                          str(mode), str(reps), buf, index, bits).split()))
                assert len(value) == 6 and min(value[:2]) > 0
                return value

            rows = [play(label, 1) for label in labels]
            assert len({tuple(row[2:]) for row in rows}) == 1
            reps = max(1, math.ceil(8e6 / min(row[0] for row in rows)))
            ref = play("short", reps)[2:]
            blocks = []
            for _ in range(23):
                rng.shuffle(labels)
                window = {tag: [0, 0] for tag in labels}
                for tag in labels + labels[::-1]:
                    row = play(tag, reps)
                    assert row[2:] == ref
                    for c in (0, 1):
                        window[tag][c] += row[c]
                blocks.append(window)
            timing[f"{name}/{mode}"] = dict(reps=reps, records=ref, blocks=blocks)
    save("timings", timing)
    probe = w / "probe.c"
    probe.write_text(r'''
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
int main(int argc,char **argv)
{
  volatile char local = (char)argc;
  printf("%" PRIxPTR " %" PRIxPTR "\n", (uintptr_t)&local, (uintptr_t)argv[0]);
  return 0;
}
''')
    short = w / "test-base"
    longer = w / "test-base-copy"
    run("clang", "-O2", "-no-pie", probe, "-o", short)
    shutil.copy2(short, longer)
    positions = {}
    for tag, name in (("short", short), ("long", longer), ("active-one", short), ("active-two", longer)):
        if tag.startswith("active-"):
            active.unlink(missing_ok=True)
            os.link(name, active)
            name = active
        positions[tag] = [int(n,16) for n in get("setarch", "x86_64", "-R", name, "private").split()]
    assert positions["active-one"] == positions["active-two"]
    save("addresses", positions)
    save("complete", dict(complete=True, source=source))
