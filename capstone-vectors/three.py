import json
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(root, work, source, build, lib, ice, flags, save, config, cases):
    read = lambda f: json.loads(f.read_bytes())
    run = lambda *a: sp.run(a, check=True)
    get = lambda *a: sp.check_output(a, text=True).strip()
    run("cmake", "--build", build, "--target", "capstone_x86_printer_access", "--parallel", "4")
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wrapped = ("X86_get_op_access", "X86_option", "X86_postprinter", "X86_scanNativeBatch",
               "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss")
    target = work / "access-probe"
    run("clang", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
        "-I", source / "include", root / "routes.c", lib, *flags, helper,
        "-Wl,-T," + str(source / "arch/X86/X86PrinterAccess.ld"),
        *("-Wl,--wrap=" + n for n in wrapped), "-o", target)
    proven = {n:cases[n + "/1"][1:] for n in ("libmvec-amd64", "putty-complete", "openssl-expanded")}
    blas, bm = openblas(work, read(root / "openblas.json"))
    vlc, vm = vlc_cases(work, read(root / "vlc.json"))
    save("inputs", dict(openblas=bm, vlc=vm))
    proven.update({n:(blas|vlc)[n] for n in ("vlc-x264-sse2","vlc-avcodec-avx2","openblas-i386-nehalem")})
    report = {}
    for name, (body, index, bits) in proven.items():
        first, *rows = get(target, body, index, bits).splitlines()
        queries, operands = [], []
        verified = None
        for row in rows:
            label, *fields = row.split()
            values = list(map(int, fields))
            if label == "queries":
                queries.append(values)
            elif label == "operands":
                operands.append(values)
            else:
                assert label == "summary" and verified is None
                verified = values
        assert verified[0] == int(first.split()[0]) == sum(x[3] for x in operands)
        assert len(queries) == 18 and len(operands) == 32
        report[name] = dict(records=first, queries=queries, operands=operands, verified=verified)
    spec = read(root / "source.json")
    save("observed", dict(source=spec, report=report))
    save("complete", dict(complete=True, source=spec))
