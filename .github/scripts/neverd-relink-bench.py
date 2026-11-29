"""Paired Release benchmark of the last and proposed MIPS toolchains."""

import hashlib
import json
import os
import platform
import random
import shutil
import statistics as stats
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from time import perf_counter
from types import SimpleNamespace

from elftools.elf.elffile import ELFFile

if sys.platform == "win32":
    from neverd_windows_child_cpu import child_cpu
else:
    import resource

p = Path(__file__).resolve().parent
repo = p.parent.parent
sys.path.insert(0, str(repo / "scripts"))
import check_mips_elf_relink as m  # noqa: E402

windows = sys.platform == "win32"
suffix = ".exe" if windows else ""
locations = [Path(arg).resolve() for arg in sys.argv[3:7]]
if not locations:
    locations = [p / "r22-bin", p / "r23-bin"]
toolchains = dict(zip(("parent", "candidate", "control_a", "control_b"), locations, strict=True))
full_pair = os.environ.get("NEVERD_PAIR_FULL_INSTALLATIONS") == "1"
cli = p.parent / "bin" / ("neverd" + suffix)
clis = {label: folder / ("neverd" + suffix) if full_pair else cli for label, folder in toolchains.items()}
cli_envs = {}
provenance = {}
for label, executable in clis.items():
    if not full_pair:
        continue
    folder = executable.parent
    record = json.loads((folder / "source.json").read_text())
    assert all(m.digest(folder / name) == value for name, value in record["files"].items())
    env = dict(os.environ)
    env["PATH"] = str(folder) + os.pathsep + env["PATH"]
    env_key = "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"
    if not windows:
        env[env_key] = str(folder)
    probe_env = env.copy()
    if sys.platform == "darwin":
        probe_env["DYLD_PRINT_LIBRARIES"] = "1"
    elif not windows:
        probe_env["LD_DEBUG"] = "libs"
    probe = subprocess.run([executable, "--version"], env=probe_env, check=True, capture_output=True, text=True)
    if not windows:
        assert any(str(folder) in line and "libneverd" in line for line in probe.stderr.splitlines())
    cli_envs[executable] = env
    provenance[label] = record
assert full_pair
assert provenance["parent"]["neverd"] == "b8611d1e26a2e29974fed9617e3dc589ae03b470"
assert provenance["candidate"]["neverd"] == "e3f5149860b97c5a2f1997589f79b812ad8238f6"
pinned_dependencies = {
    "neverd_highway": "1693ca7926ed12c5520623564e465cff97d93374",
    "neverd_mimalloc": "e8e7bc41ce904b4c83fe20e87d93f24d5286315a",
    "neverd_simdjson": "edb7016c62efbe6155226896cdba5736307190e3",
    "neverd_simdutf": "8d82299606e675b50de8dc16fd118aae4b65bfde",
    "neverd_tbb": "d26e0502ca39f888c1266cbbf1e2c2226d31e41b",
    "signatures": "ef1af4c1447bbb38a227335c51e8afc7631772f0",
    "third_party/capstone": "1776b87a1888efccab631e062d02f16e2b7ca59e",
    "third_party/unicorn": "c3b31533f0707790afbb294427d6a99d7232259a"
}
for record in provenance.values():
    assert record["llvm"] == "0ccdf2738499c52055a83cc962cd71bc2356b499"
    assert record["sdk"] == "neverd-llvm-v23.0.0-r23"
    assert record["dependencies"] == pinned_dependencies
rng = random.Random(20261126)
rounds = int(sys.argv[1]) if len(sys.argv) > 1 else 32
receipt = sys.argv[2] if len(sys.argv) > 2 else "perf.json"


def run(argv):
    subprocess.run(
        list(map(str, argv)),
        env=cli_envs.get(Path(argv[0])),
        stdout=subprocess.DEVNULL,
        stderr=subprocess.PIPE,
        check=True,
    )


def guest_hash(path):
    h = hashlib.sha256()
    with path.open("rb") as source:
        image = ELFFile(source)
        for seg in image.iter_segments():
            if seg["p_type"] == "PT_LOAD":
                h.update(str((seg["p_vaddr"], seg["p_flags"], seg["p_memsz"])).encode())
                h.update(seg.data())
    return h.hexdigest()


def cpu():
    if windows:
        return child_cpu()
    t = resource.getrusage(resource.RUSAGE_CHILDREN)
    return t.ru_stime + t.ru_utime


def measure(commands):
    w, t = perf_counter(), cpu()
    for cmd in commands:
        run(cmd)
    return dict(wall=perf_counter() - w, cpu=cpu() - t)


def file_id(path):
    value = path.stat()
    return (value.st_dev, value.st_ino, value.st_ctime_ns, value.st_nlink)


cli_name = "neverd" + suffix
library_name = "neverd.dll" if windows else "libneverd.so"
linker_name = "ld.lld" + suffix
identities = {
    label: {name: file_id(folder / name) for name in (cli_name, library_name, linker_name)}
    for label, folder in toolchains.items()
}
for name in identities["parent"]:
    assert len({row[name][:2] for row in identities.values()}) == 4
for label in ("control_a", "control_b"):
    assert provenance[label] == provenance["parent"]
assert provenance["candidate"]["files"][cli_name] != provenance["parent"]["files"][cli_name]
for label in toolchains:
    assert provenance[label]["files"][library_name] == provenance["parent"]["files"][library_name]
assert len({m.digest(folder / linker_name) for folder in toolchains.values()}) == 1


with TemporaryDirectory(prefix="paired-mips-", dir=p) as tmp:
    base = Path(tmp)
    assert full_pair
    compiler = p / "frontend" / ("clang" + suffix)
    compiler_id = m.digest(compiler)
    assert "0ccdf2738499c52055a83cc962cd71bc2356b499" in subprocess.check_output([compiler, "--version"], text=True)
    shapes = {"large-segments": "large", "callback-table": "callbacks", "entry-stack": "headers"}
    matrix = [
        *(m.Profile(abi, little) for abi in ("o32", "n32", "n64") for little in (False, True)),
        m.Profile("o32", False, linkage="callback-table"),
        m.Profile("n64", True, linkage="callback-table"),
        m.Profile("n32", True, linkage="large-segments"),
        m.Profile("n64", False, linkage="large-segments"),
        m.Profile("o32", False, linkage="entry-stack"),
        m.Profile("n64", True, linkage="entry-stack"),
    ]
    public_kinds = (*m.MODES, *(f"{shape}-{mode}" for shape in shapes.values() for mode in m.MODES))
    kinds = public_kinds
    commands = {k: {label: [] for label in toolchains} for k in kinds}
    know = {}
    references = {}
    for pf in matrix:
        folder = base / pf.name
        folder.mkdir()
        builder = toolchains["candidate"]
        args = SimpleNamespace(clang=compiler, mc=builder / ("llvm-mc" + suffix), llc=builder / ("llc" + suffix))
        objects = (
            m.build_entry_stack_objects(args, folder, pf)
            if pf.linkage == "entry-stack"
            else m.build_linkage_objects(args, folder, pf, m.run)
            if pf.linkage
            else m.build_arithmetic_objects(args, folder, pf)
        )
        for separate, file in ((False, "base.ld"), (True, "section.ld")):
            m.write(folder / file, m.layout(pf, separate))
        m.encode(
            folder / "manifest.json",
            dict(
                objects=objects,
                original="calc.o",
                replacement="updated.o",
                function="calc",
                layout="base.ld",
                sectionLayout="section.ld",
                section=".calc.update",
                linuxPageSize=65536,
            ),
        )
        staged = folder / "updated" / "calc.o"
        staged.parent.mkdir()
        shutil.copyfile(folder / "updated.o", staged)
        replacement_inputs = [staged if name == "calc.o" else folder / name for name in objects]
        for label, tools in toolchains.items():
            driver = tools / ("ld.lld" + suffix)
            original = folder / (label + ".elf")
            run(
                [
                    driver,
                    "-static",
                    "-T",
                    folder / "base.ld",
                    "-o",
                    original,
                    *[folder / o for o in objects],
                ]
            )
            hashes = [guest_hash(original)]
            for mode in m.MODES:
                output = folder / (label + mode + ".elf")
                cmd = [
                    clis[label],
                    "patch",
                    original,
                    f"--relink={folder}/manifest.json",
                    f"--linker-path={driver}",
                    f"--mode={mode}",
                    "-o",
                    output,
                ]
                run(cmd)
                hashes.append(guest_hash(output))
                layout = folder / ("section.ld" if mode == "section" else "base.ld")
                reference = folder / "expected.elf"
                run([driver, "-static", "-T", layout, "-o", reference, *replacement_inputs])
                wanted = m.digest(reference)
                assert m.digest(output) == wanted, (pf.name, mode, label)
                references[str(output)] = wanted
                kind = f"{shapes[pf.linkage]}-{mode}" if pf.linkage in shapes else mode
                commands[kind][label].append(cmd)
            if pf.name in know:
                assert know[pf.name] == hashes, pf.name
            know[pf.name] = hashes
    # Windows child CPU accounting needs batches that exceed its timer resolution.
    if windows:
        for workload in commands.values():
            for batch in workload.values():
                batch *= (8 + len(batch) - 1) // len(batch)
    names = tuple(toolchains)
    assert rounds % 4 == 0
    for mode in kinds:
        for side in names:
            measure(commands[mode][side])
    rows = {mode: [] for mode in kinds}
    # Each installation occupies each timing position once per block. Every
    # directed pair of distinct installations also occurs once in adjacent positions.
    order_design = [(0, 1, 3, 2), (1, 2, 0, 3), (2, 3, 1, 0), (3, 0, 2, 1)]
    for offset in range(0, rounds, 4):
        designs = {}
        for mode in kinds:
            perm = list(order_design)
            rng.shuffle(perm)
            designs[mode] = perm
        for j in range(4):
            for mode in (reversed(kinds) if (offset // 4 + j) % 2 else kinds):
                order = [names[i] for i in designs[mode][j]]
                observations = {side: measure(commands[mode][side]) for side in order}
                rows[mode].append({"order": order, **observations})
    for path, expected in references.items():
        assert m.digest(Path(path)) == expected, path
    for side, folder in toolchains.items():
        for name in identities[side]:
            assert identities[side][name] == file_id(folder / name)
    assert m.digest(compiler) == compiler_id
    result = dict(compiler_sha256=compiler_id,
        sources=provenance, programs=know, host=platform.platform(), rounds=rounds,
        installations={side: folder.name for side, folder in toolchains.items()},
        files=identities, linker_sha256={side: m.digest(folder / linker_name) for side, folder in toolchains.items()},
        commands_per_mode={mode: len(commands[mode]["parent"]) for mode in kinds},
        samples=rows,
    )
    m.encode(p / receipt, result)
    print(f"Verified {rounds} four-installation rounds for each patch mode.", flush=True)
