import hashlib
import json
import math
import os
import random
import subprocess as sp


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    run = lambda *args: sp.run(args, check=True)
    get = lambda *args: sp.check_output(args, text=True).strip()
    src = json.loads((r / "source.json").read_bytes())
    assert get("git", "-C", base, "write-tree") == src["base"]["tree"]
    save("cpu", json.loads(get("lscpu", "--json")))
    run("cmake", "--build", build, "--target", "capstone_x86_printer_access", "--parallel", "4")
    archive, = build.rglob("libcapstone_x86_printer_access.a")

    compile_args = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    wrap = ["-Wl,--wrap=" + name for name in ("X86_get_op_access", "X86_option",
            "X86_postprinter", "X86_scanNativeBatch", "X86_decodeRegisterFallback32",
            "X86_decodeATT32VectorMiss")]
    linker = [archive, *wrap, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    checks = {}
    for case in ("base", "SPLIT", "MERGE"):
        selected = [] if case == "base" else ["-DX86_" + case + "_FIRST_TEXT_BLOCKS"]
        run("clang", "-O3", "-std=gnu11", "-I", base / "include",
            *selected, r / "test.c", "-o", w / "text-size-test")
        checks[case] = get(w / "text-size-test")
    save("guard", checks)
    assert tuple(src) == ("base", "entry")
    for label, node in src.items():
        patch = r / (label + ".patch")
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
            run("cmake", "--build", build, "--target", "capstone_static",
                "capstone_x86_printer_access", "--parallel", "4")
        assert get("git", "-C", base, "write-tree") == node["tree"]
        for tag in ("bounded", "split", "combined"):
            defs = ["-DBOUNDED_TEXT_SIZE"]
            if tag != "bounded":
                defs += ["-DX86_"+("SPLIT" if tag=="split" else "MERGE")+"_FIRST_TEXT_BLOCKS"]
            run(*compile_args, *defs, r / "intel-driver.cpp", lib, *flags, *linker,
                "-o", w / (label + "-" + tag))
    run(*compile_args, r / "intel-only.cpp", ice, *flags, "-o", w / "ice")
    active = w / "active-benchmark"
    import openblas
    blas, inputs = openblas.prepare(w, json.loads((r / "openblas.json").read_bytes()))
    save("openblas-inputs", inputs)
    selected = {"putty-32-0.85": cases["putty-32-0.85/0"][1:],
        "putty-complete": cases["putty-complete/0"][1:],
        "libmvec-amd64": cases["libmvec-amd64/0"][1:],
        **{k:v for k,v in blas.items() if k in ("openblas-i386-nehalem", "openblas-i386-core2")}}
    assert len(selected) == 5
    rows = {}
    for sample, (buf, ix, bits) in selected.items():
        for mode in (1, 2):
            lane = sample + "/" + str(mode)
            ways = [("entry-" + tag, "private") for tag in ("bounded", "split", "combined")]
            ways += [("ice", "fast")]
            def call(way, reps):
                target, engine = way
                active.unlink(missing_ok=True)
                os.link(w / target, active)
                q = tuple(map(int, get("setarch", "x86_64", "-R", active, engine, str(mode), str(reps),
                                      buf, ix, bits).split()))
                assert len(q) == 6 and min(q[:2]) > 0
                return q
            short = {way: call(way, 1) for way in ways}
            assert len(set(v[2:5] for v in short.values())) == 1
            assert len({short[way][2:] for way in ways if way[1] == "private"}) == 1
            reps = max(1, math.ceil(9e6 / min(v[0] for v in short.values())))
            expected = {way: call(way, reps)[2:] for way in ways}
            blocks = []
            rng = random.Random(lane + os.environ["GITHUB_RUN_ID"] + os.environ["RUNNER_NAME"])
            for _ in range(23):
                rng.shuffle(ways)
                block = {}
                for way in ways + ways[::-1]:
                    q = call(way, reps)
                    assert q[2:] == expected[way]
                    both = block.setdefault("/".join(way), [0, 0])
                    both[0] += q[0]
                    both[1] += q[1]
                blocks.append(block)
            rows[lane] = dict(blocks=blocks, records={"/".join(k): v for k, v in expected.items()})
    save("timings", rows)
    save("complete", dict(complete=True, source=src,
        lib=hashlib.sha256(lib.read_bytes()).hexdigest(), ice=hashlib.sha256(ice.read_bytes()).hexdigest()))
