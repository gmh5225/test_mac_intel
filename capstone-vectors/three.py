from hashlib import sha256
import json
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    read = lambda p: json.loads(p.read_bytes())
    source = read(r / "source.json")
    assert tuple(source) == ("base",)
    assert sha256((r / "base.patch").read_bytes()).hexdigest() == source["base"]["sha256"]
    assert sp.check_output(["git", "-C", base, "write-tree"], text=True).strip() == source["base"]["tree"]
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    selected = {k: cases[k + "/0"][1:] for k in ("libmvec-amd64", "putty-complete", "openssl-expanded", "putty-32-0.85")}
    selected.update({k: (blas | vlc)[k] for k in ("openblas-i386-nehalem", "openblas-i386-core2", "vlc-avcodec-avx2", "vlc-x264-sse2")})
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    sp.run(["cmake", "--build", build, "--parallel", "4", "--target", "capstone_static", "capstone_x86_printer_access"], check=True)
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss")]
    exe = w / "register-distribution"
    sp.run(["clang", "-O2", "-std=gnu99", "-I", base / "include", r / "routes.c",
            lib, *flags, helper, *wrappers, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"),
            "-o", exe], check=True)
    report = {}
    for sample, (buf, index, bits) in selected.items():
        rows = sp.check_output([exe, buf, index, bits], text=True).splitlines()
        counts = [int(i) for i in rows.pop(0).split()[1::2]]
        levels, forms, totals = {}, {}, {}
        for row in rows:
            kind, *values = row.split()
            values = list(map(int, values))
            group = dict(shape=forms, search=levels, summary=totals)[kind]
            group[values[0]] = values[1:]
        assert counts[0] and sum(f[0] for f in forms.values()) == counts[0]
        report[sample] = dict(counts=counts, forms=forms, searches=levels, totals=totals)
    save("records", report)
    save("complete", dict(complete=True, source=source))
