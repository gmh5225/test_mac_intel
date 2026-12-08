import hashlib
import json
import math
import os
import platform
import random
import shutil
import subprocess as sp

def group(root, work, base, build, lib, ice_lib, flags, save, config, cases):
    get = lambda *args: sp.check_output(args, text=True).strip()
    register = lambda file: (file.stat().st_ino, hashlib.sha256(file.read_bytes()).hexdigest())
    assert platform.machine() == "x86_64"
    save("cpu", json.loads(get("lscpu", "--json")))
    sp.run(["cmake", "--build", build, "--target", "capstone_x86_printer_access", "--parallel", "4"], check=True)
    helper, = build.rglob("libcapstone_x86_printer_access.a")
    wrappers = [helper, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    wrappers += ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                 "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss")]
    cap = work / "capstone"
    ice = work / "iced"
    common = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    sp.run([*common, root / "intel-driver.cpp", lib, *flags, *wrappers, "-o", cap], check=True)
    sp.run([*common, root / "intel-only.cpp", ice_lib, *flags, "-o", ice], check=True)
    assert " X86_disasmIterText" in get("nm", "--defined-only", cap)
    assert " X86_disasmIterText" not in get("nm", "--defined-only", ice)
    assert " iced_run" in get("nm", "--defined-only", ice)
    shutil.copyfile(cap, work / "capstone-copy")
    shutil.copyfile(ice, work / "iced-copy")
    for filename in (cap, ice, work/"capstone-copy", work/"iced-copy"):
        filename.chmod(0o555)
    roles = {"cap-full": (cap, "private"), "cap-first": (cap, "private-first"),
             "ice-full": (ice, "fast"), "ice-first": (ice, "fast-first")}
    variants = {role + suffix: (exe.with_name(exe.name + suffix), selector)
                for role, (exe, selector) in roles.items() for suffix in ("", "-copy")}
    images = {role: register(exe) for role, (exe, _) in variants.items()}
    assert images["cap-full"] == images["cap-first"] and images["ice-full"] == images["ice-first"]
    assert all(images[k][1] == images[k + "-copy"][1] for k in roles)
    affinity = ["setarch", platform.machine(), "-R"]
    timings = {}
    samples = ["libmvec-amd64", "putty-complete", "openssl-expanded"]
    for program in samples:
        for mode in (1, 2):
            name = f"{program}/{mode}"
            _, data, index, bits = cases[name]
            assert bits == "64"
            def sample(role, repeats):
                exe, select = variants[role]
                elapsed = list(map(int, get(*affinity, exe, select, str(mode), str(repeats), data, index, bits).split()))
                assert len(elapsed) == 6 and min(elapsed[:2]) > 0
                return elapsed
            warm = {role: sample(role, 1) for role in variants}
            assert len({tuple(x[2:5]) for x in warm.values()}) == 1
            assert warm["cap-full"][-1] != warm["cap-first"][-1]
            assert warm["ice-full"][-1] != warm["ice-first"][-1]
            repeats = max(1, int(math.ceil(12e6 / min(x[0] for x in warm.values()))))
            records = {role: sample(role, repeats)[2:] for role in variants}
            assert len({tuple(x[:3]) for x in records.values()}) == 1
            order = list(variants)
            rng = random.Random(name + platform.node() + os.environ["GITHUB_RUN_ID"])
            blocks = []
            for _ in range(15):
                rng.shuffle(order)
                block = {r: [0, 0] for r in order}
                for role in order + order[::-1]:
                    x = sample(role, repeats)
                    assert x[2:] == records[role]
                    block[role][0] += x[0]
                    block[role][1] += x[1]
                blocks.append(block)
            timings[name] = dict(records=records, repeats=repeats, blocks=blocks)
    assert images == {role: register(exe) for role, (exe, _) in variants.items()}
    save("timings", timings)
    save("complete", dict(complete=True, source=json.loads((root/"source.json").read_bytes()), images=images))
