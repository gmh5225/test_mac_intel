from pathlib import Path
import hashlib
import json
import math
import platform
import random
import shutil
import statistics
import subprocess as sp

from call_cost import cost, measured_source


def timing(programs, mode, blob, index, bits, domain, blocks, seed):
    def run(engine, reps):
        argv = [programs[engine], engine, str(mode), str(reps), blob, index, bits]
        row = list(map(int, sp.check_output(argv, text=True).split()))
        assert row[2:4] == [x * reps for x in domain[:2]], row
        assert row[0] > 0 and row[1] > 0
        if reps == 1:
            assert row[4] == domain[2], row
        return row

    engines = tuple(programs)
    reps = {}
    reference = {}
    for engine in engines:
        cal = min(run(engine, 1)[0] for _ in range(3))
        reps[engine] = max(1, min(4096, math.ceil(16_000_000 / cal)))
        reference[engine] = run(engine, reps[engine])[2:]

    rng = random.Random(seed)
    first = list(engines) * (blocks // len(engines))
    rng.shuffle(first)
    rows = []
    for lead in first:
        row = {}
        for engine in (lead, *(v for v in engines if v != lead)):
            sample = run(engine, reps[engine])
            assert sample[2:] == reference[engine], sample
            row[engine] = [v / (reps[engine] * domain[0]) for v in sample[:2]]
        rows.append(row)
    capstone = engines[0]
    return {
        'reps': reps,
        'blocks': rows,
        'median_ns_per_record': {
            engine: [statistics.median(row[engine][column] for row in rows) for column in (0, 1)]
            for engine in engines
        },
        'iced_over_capstone': [
            statistics.median(row['iced'][column] / row[capstone][column] for row in rows)
            for column in (0, 1)
        ],
    }


def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    assert platform.machine() == 'x86_64'

    def run(*args, **kwargs):
        sp.run(args, check=True, **kwargs)

    def get(*args):
        return sp.check_output(args, text=True).strip()

    run('cmake', '--build', build, '--parallel', '4', '--target', 'capstone_x86_printer_access')
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    helpers = [helper, '-Wl,--wrap=X86_get_op_access', '-Wl,--wrap=X86_option',
               '-Wl,--wrap=X86_postprinter', '-Wl,--wrap=X86_scanNativeBatch',
               '-Wl,-T,' + str(base / 'arch/X86/X86PrinterAccess.ld')]
    save('cpu', json.loads(get('lscpu', '--json')))
    save('tested-source', dict(commit=m['base_commit'], iced=m['iced_revision']))

    gas_work = w / 'gas-profile'
    gas_work.mkdir()
    ice = r.parent / 'iced-source'
    cargo = (r / 'Cargo.toml').read_text().replace('ICED_ROOT', str(ice)).replace('"intel"', '"gas"')
    (gas_work / 'Cargo.toml').write_text(cargo)
    source = (r / 'iced.rs').read_text().replace('IntelFormatter', 'GasFormatter')
    (gas_work / 'iced.rs').write_text(source + (r / 'gas-smoke.rs').read_text())
    shutil.copyfile(r / 'Cargo.lock', gas_work / 'Cargo.lock')
    run('cargo', 'build', '--locked', '--release', cwd=gas_work)
    gas = gas_work / 'target/release/libiced_compare.a'
    native = w / 'capstone-profile'
    iced = w / 'iced-profile'
    census = w / 'scalar-census'
    common = ('clang++', '-std=c++17', '-O3', '-DNDEBUG')
    run(*common, '-I', base, '-I', base / 'include', measured_source(r, w, 'att-driver.cpp'),
        lib, *helpers, *flags, '-o', native)
    run(*common, measured_source(r, w, 'gas-only.cpp'), gas, *flags, '-o', iced)
    run(*common, '-I', base / 'include', r / 'scalar-census.cpp', lib, *flags, '-o', census)
    save('programs', {f.name: hashlib.sha256(f.read_bytes()).hexdigest() for f in (native, iced, census)})

    result = {}
    for sample in ('putty-complete', 'libmvec-amd64', 'openssl-expanded'):
        _, blob, original_index, bits = cases[sample + '/0']
        assert bits == '64'
        stem = w / (sample + '-family')
        sizes = {}
        for row in get(census, blob, original_index, stem).splitlines():
            name, count, ranges, byte_count = row.split()
            sizes[name] = dict(records=int(count), ranges=int(ranges), bytes=int(byte_count))
        full_lines = original_index.read_text().splitlines()
        assert sum(v['bytes'] for v in sizes.values()) == sum(int(line.split()[1]) for line in full_lines)
        valid = sum(v['records'] for name, v in sizes.items() if name != 'invalid')
        sample_result = result[sample] = {'counts': sizes, 'profiles': {}}
        for name in ('whole', 'relative', 'stack-control', 'stack-registers', 'legacy-memory',
                     'legacy-other', 'vex-evex'):
            if name == 'whole':
                index = original_index
                expected = [valid, sizes['invalid']['records']]
            else:
                if not sizes[name]['records']:
                    continue
                index = Path(str(stem) + '.' + name + '.tsv')
                assert len(index.read_text().splitlines()) == sizes[name]['ranges']
                expected = [sizes[name]['records'], 0]
            sample_result['profiles'][name] = {}
            modes = (1, 2, 4) if name in ('whole', 'relative', 'stack-control', 'stack-registers') else (1, 2)
            for mode in modes:
                detail = {}
                for engine, exe in (('private', native), ('iced', iced)):
                    row = cost(w, [exe, engine, str(mode), '1', blob, index, bits])
                    row['functions'] = row['functions'][:36]
                    detail[engine] = row
                domain = detail['private']['domain']
                assert domain[:2] == expected and domain == detail['iced']['domain'], (sample, name, mode, detail)
                record = {'callgrind': detail}
                if mode != 4:
                    record['paired'] = timing({'private': native, 'iced': iced}, mode, blob, index, bits,
                                              domain, blocks=12, seed=795100 + len(name) + mode)
                if name == 'whole' and mode != 4:
                    public = cost(w, [native, 'capstone', str(mode), '1', blob, index, bits])
                    public['functions'] = public['functions'][:36]
                    assert public['domain'] == domain and public['output'] == detail['private']['output']
                    record['public'] = public
                sample_result['profiles'][name][mode] = record
                save('profile-results', result)
    save('complete', dict(complete=True, samples=len(result)))
