from collections import Counter
from elftools.elf.elffile import ELFFile
from pathlib import Path
import hashlib
import io
import json
import math
import platform
import random
import statistics
import subprocess as sp

from call_cost import cost
from profile_corpus import deb_binary


def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    def get(*args):
        return sp.check_output(args, text=True).strip()

    def run(*args):
        sp.run(args, check=True)

    sha = lambda b: hashlib.sha256(b).hexdigest()
    rd = lambda f: json.loads(f.read_bytes())
    run('cmake', '--build', build, '--target', 'capstone_x86_printer_access', '--parallel', '4')
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    isa = platform.machine()
    arm = isa == 'aarch64'
    linker = 'X86PrinterAccessAArch64.ld' if arm else 'X86PrinterAccess.ld'
    extras = [helper, '-Wl,--wrap=X86_get_op_access', '-Wl,--wrap=X86_option', '-Wl,--wrap=X86_postprinter',
              '-Wl,-T,' + str(base / 'arch/X86' / linker)]
    extras.append('-Wl,--wrap=X86_decodeI386Full' if arm else '-Wl,--wrap=X86_scanNativeBatch')
    source = (r / 'foreign-cost.cpp').read_bytes()
    exe = w / 'foreign-cost'
    run('clang++', '-std=c++17', '-O3', '-DNDEBUG', '-I', base / 'include',
        r / 'foreign-cost.cpp', lib, *extras, *flags, '-o', exe)
    save('profile-program', dict(binary=sha(exe.read_bytes()), source=sha(source), isa=isa,
                                 capstone=m['base_commit'], compiler=get('clang', '--version')))
    save('cpu', json.loads(get('lscpu', '--json')))
    inputs = {}
    refs = rd(r / 'previous-inputs.json')
    checks = rd(r / 'arm-inputs.json')
    for spec in rd(r / 'training.json'):
        arch = spec['arch']
        deb = w / (arch + '.deb')
        run('curl', '-fsSL', '--retry', '4', '--retry-all-errors', '--max-time', '160', spec['url'], '-o', deb)
        assert sha(deb.read_bytes()) == spec['package_sha256'] == refs[arch]['package']
        for tool in ('ls', 'cat'):
            binary = deb_binary(deb, tool)
            section = ELFFile(io.BytesIO(binary)).get_section_by_name('.text')
            text, ip = section.data(), section['sh_addr']
            if tool == 'ls':
                assert sha(binary) == refs[arch]['binary'] and sha(text) == refs[arch]['text']
            if arch == 'arm':
                assert sha(binary) == checks[tool]['binary'] and sha(text) == checks[tool]['text']
            name = arch + '-' + tool
            blob = w / (name + '.text')
            blob.write_bytes(text)
            inputs[name] = ('aarch64' if arch == 'arm64' else arch, blob, str(ip), sha(text), sha(binary))
        deb.unlink()
    save('inputs', {n: dict(isa=a, address=ip, text=t, binary=b) for n, (a, _, ip, t, b) in inputs.items()})

    report = {}
    for name, (arch, blob, ip, _, _) in inputs.items():
        modes = (0, 1, 3, 2)
        info = report[name] = {}
        for mode in modes:
            argv = [exe, arch, blob, str(mode), '1', ip]
            row = cost(w, argv)
            row['functions'] = row['functions'][:35]
            info[mode] = dict(ir=row)
        domain, = {tuple(row['ir']['domain']) for row in info.values()}
        assert domain[0] > 0

        def score(mode, repetitions):
            argv = (exe, arch, blob, str(mode), str(repetitions), ip)
            row = list(map(int, get(*argv).split()))
            assert row[2:4] == [n * repetitions for n in domain[:2]]
            return row

        reps = {mode: max(1, math.ceil(12_000_000 / min(score(mode, 1)[0] for _ in range(3)))) for mode in modes}
        expected = {mode: score(mode, reps[mode])[2:] for mode in modes}
        dist = {mode: [] for mode in modes}
        mix = list(modes)
        rng = random.Random(name)
        for _ in range(15):
            rng.shuffle(mix)
            for mode in mix:
                row = score(mode, reps[mode])
                assert row[2:] == expected[mode]
                dist[mode].append([ns / row[2] for ns in row[:2]])
        for mode in modes:
            info[mode]['cpu_wall_ns_per_record'] = [statistics.median(row[clock] for row in dist[mode])
                                                    for clock in (0, 1)]
        save('foreign-cost', report)
    counts = Counter(d[0] for d in inputs.values())
    assert len(report) == 10 and len(counts) == 5 and set(counts.values()) == {2}
    save('complete', dict(complete=True, samples=len(report), isa=isa, capstone=m['base_commit']))
