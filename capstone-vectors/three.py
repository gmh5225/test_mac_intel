from elftools.elf.elffile import ELFFile
from hashlib import sha256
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
    assert tuple(source) == ("base","entry")
    save("cpu", json.loads(get("lscpu", "--json")))
    vlc, md = vlc_cases(w, read(r / "vlc.json"))
    selected = {k: vlc[k] for k in ('vlc-avcodec-avx2','vlc-x264-sse2')}
    save('inputs',md)
    run('cmake','-S',build.parent/'project','-B',build,'-DCMAKE_C_FLAGS=-gline-tables-only')
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel",)
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "gas.cpp", ice, *flags, "-o", w / "gas")

    run('cmake','--build',build,'--parallel','4','--target','capstone_static','capstone_x86_printer_access')
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    interpose = ['-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id']
    run("clang++", w/'intel.o',lib,*flags,helper,*wrappers,*interpose,'-o',w/'base-standard')
    from pc_profile import attribute
    attribute(r,w,selected,w/'gas',save)
    save("complete", dict(complete=True,source=source))
