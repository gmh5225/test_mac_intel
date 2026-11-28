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
locations = [Path(arg).resolve() for arg in sys.argv[3:5]]
if not locations:
    locations = [p / "r12-bin", p / "r20-bin"]
toolchains = dict(zip(("r12", "r20"), locations, strict=True))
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
if full_pair and "neverd" in provenance["r12"]:
    pinned = {'r12': {'third_party/capstone': '19cb1f66cb67d44e47ae8d4a10686549cb75e73f', 'third_party/unicorn': '456fbb3b4f4b1c08ac95a562b736cd289c286ff4', 'signatures': 'ef1af4c1447bbb38a227335c51e8afc7631772f0'}, 'r20': {'third_party/capstone': '19cb1f66cb67d44e47ae8d4a10686549cb75e73f', 'third_party/unicorn': 'c3b31533f0707790afbb294427d6a99d7232259a', 'signatures': 'ef1af4c1447bbb38a227335c51e8afc7631772f0'}}
    for release, expected in pinned.items():
        assert all(provenance[release]["dependencies"][name] == revision for name, revision in expected.items())
    assert {k: v for k, v in provenance["r12"]["dependencies"].items() if k not in pinned["r12"]} == {k: v for k, v in provenance["r20"]["dependencies"].items() if k not in pinned["r20"]}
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


def report(rows):
    result = {}
    for key in ("cpu", "wall"):
        ratios = [(r["r20"][key] / r["r12"][key] - 1) * 100 for r in rows]
        estimates = sorted(
            stats.median(rng.choices(ratios, k=len(ratios))) for _ in range(6000)
        )
        result[key] = {
            "r12_s": stats.median(r["r12"][key] for r in rows),
            "r20_s": stats.median(r["r20"][key] for r in rows),
            "paired_pct": stats.median(ratios),
            "median_95_pct": [estimates[149], estimates[5849]],
            "iqr_pct": [stats.quantiles(ratios)[0], stats.quantiles(ratios)[2]],
        }
    return result


with TemporaryDirectory(prefix="paired-mips-", dir=p) as tmp:
    base = Path(tmp)
    assert full_pair
    shapes = {"large-segments": "large", "callback-table": "callbacks"}
    matrix = [
        m.Profile("o32", True),
        m.Profile("n32", False, historical_isa=5, shrinking=True),
        m.Profile("o32", False, linkage="callback-table"),
        m.Profile("n64", True, linkage="callback-table"),
        m.Profile("n32", True, linkage="large-segments"),
        m.Profile("n64", False, linkage="large-segments"),
    ]
    public_kinds = (*m.MODES, *(f"{shape}-{mode}" for shape in shapes.values() for mode in m.MODES))
    kinds = public_kinds
    commands = {k: {label: [] for label in toolchains} for k in kinds}
    know = {}
    references = {}
    for pf in matrix:
        folder = base / pf.name
        folder.mkdir()
        builder = toolchains["r20"]
        args = SimpleNamespace(mc=builder / ("llvm-mc" + suffix), llc=builder / ("llc" + suffix))
        objects = (
            m.build_linkage_objects(args, folder, pf, m.run)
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
    if windows:
        # Windows accounts child CPU in scheduler ticks. Batch each shape so
        # the small programs also span multiple ticks per paired observation.
        for kind in kinds:
            for label in toolchains:
                batch = commands[kind][label]
                repetitions = (8 + len(batch) - 1) // len(batch)
                commands[kind][label] = batch * repetitions
    rows = {k: [] for k in kinds}
    same_rows = {k: [] for k in kinds}
    for k in kinds:
        for label in toolchains:
            measure(commands[k][label])
    trials = []
    for offset in range(0, rounds, 4):
        block = [(False, False), (False, True), (True, False), (True, True)]
        rng.shuffle(block)
        trials.extend(block[:rounds - offset])
    for reverse_versions, reverse_modes in trials:
        for k in (reversed(kinds) if reverse_modes else kinds):
            order = list(toolchains)
            if reverse_versions:
                order.reverse()
            for control in ((True, False) if reverse_modes else (False, True)):
                row = {"order": order, "reverse_modes": reverse_modes}
                for label in order:
                    row[label] = measure(commands[k]["r20" if control else label])
                (same_rows if control else rows)[k].append(row)
    for path, wanted in references.items():
        assert m.digest(Path(path)) == wanted, path
    meta = {
        label: subprocess.check_output([t / ("ld.lld" + suffix), "--version"], text=True).strip()
        for label, t in toolchains.items()
    }
    result = dict(
        revisions=meta,
        host=platform.platform(),
        cli_sha256={label: m.digest(path) for label, path in clis.items()} if full_pair else m.digest(cli),
        sources=provenance,
        programs=know,
        cli_commands_per_trial=sum(len(commands[k]["r12"]) for k in public_kinds),
        installations={label: folder.name for label, folder in toolchains.items()},
        rounds=rounds,
        summary={k: report(v) for k, v in rows.items()},
        samples=rows,
        same_installation_samples=same_rows,
        same_installation_summary={k: report(values) for k, values in same_rows.items()},
        commands_per_shape={k: len(commands[k]["r12"]) for k in public_kinds},
    )
    m.encode(p / receipt, result)
    print(json.dumps(result["summary"], indent=2))
