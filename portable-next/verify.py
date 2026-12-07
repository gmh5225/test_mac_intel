from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import subprocess as sp

from openblas import prepare
from vlc import cases as prepare_vlc

p = Path(__file__).resolve().parent
src = p.parent/'source'
out = p.parent/'evidence'
out.mkdir(exist_ok=True)
read = lambda path: json.loads(path.read_bytes())
get = lambda *args: sp.check_output(args, text=True)
run = lambda *args: sp.run(args, check=True)
sha = lambda data: hashlib.sha256(data).hexdigest()
meta = read(p/'source.json')
assert get('git', '-C', src, 'rev-parse', 'HEAD').strip() == meta['base']['commit']


def save(name, data):
    (out/(name+'.json')).write_text(json.dumps(data, indent=2)+'\n')


with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as directory:
    work = Path(directory)
    (work/'CMakeLists.txt').write_text('''cmake_minimum_required(VERSION 3.22)
project(pe32_route_census C CXX)
add_subdirectory("'''+str(src)+'''" capstone)
add_executable(route_probe "'''+str(p/'probe.c')+'''")
target_link_libraries(route_probe PRIVATE capstone_static m)
target_link_options(route_probe PRIVATE LINKER:--wrap=cs_decode_full_insn)
''')
    all_cases, inputs = prepare(work, read(p/'openblas.json'))
    corpus = {name: item for name,item in all_cases.items() if item[2]=='32'}
    assert len(corpus) == 2
    vlc, vlc_inputs = prepare_vlc(work, read(p/'vlc.json'))
    assert len(vlc)==6 and all(x[2]=='32' for x in vlc.values())
    corpus.update(vlc)
    save('inputs', dict(openblas=inputs, vlc=vlc_inputs))
    baseline, report = {}, {}
    for role in ('base', 'entry'):
        run('git', '-C', src, 'read-tree', '--reset', '-u', 'HEAD')
        node = meta[role]
        patch = p/(role+'.patch')
        assert sha(patch.read_bytes()) == node['sha256']
        if patch.stat().st_size:
            run('git', '-C', src, 'apply', '--index', patch)
        assert get('git','-C',src,'write-tree').strip() == node['tree']
        build = work/'build'
        opts = ['-DCMAKE_BUILD_TYPE=Release', '-DCMAKE_C_COMPILER=clang', '-DCMAKE_CXX_COMPILER=clang++',
                '-DCAPSTONE_BUILD_STATIC_LIBS=ON', '-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
                '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF', '-DCAPSTONE_BUILD_CSTOOL=OFF',
                '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF', '-DCAPSTONE_BUILD_CSTEST=OFF']
        opts += [f'-DCAPSTONE_{arch}_SUPPORT=ON' for arch in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')]
        run('cmake','-S',work,'-B',build,'-G','Ninja',*opts)
        run('cmake','--build',build,'--parallel','4','--target','route_probe')
        exe = build/'route_probe'
        symbols = get('nm','--defined-only',exe)
        assert all(' '+name in symbols for name in ('X86_disasmIterText','X86_decodeATT32Record',
                                                     'decodeATTExtra32','__wrap_cs_decode_full_insn'))
        results = {}
        for syntax in ('att','intel'):
            for name, (binary, index, bits) in corpus.items():
                case=name+"/"+syntax
                assert bits == '32'
                totals, fallback, top, encodings = Counter(), Counter(), Counter(), Counter()
                records = []
                for line in get(exe, binary, index, syntax).splitlines():
                    cells = line.split('\t')
                    if cells[0] == 'invalid':
                        records.append(cells)
                        continue
                    family, memory, generic, mnemonic, address, extent, opcode, sib = cells
                    category = family + ('/mem' if memory == '1' else '/other')
                    totals[category] += 1
                    if generic == '1':
                        fallback[category] += 1
                        top[category+'/'+mnemonic] += 1
                        encodings['/'.join((opcode, 'sib' if sib=='1' else 'plain', category, mnemonic))] += 1
                    records.append([family,memory,mnemonic,address,extent,opcode,sib])
                if role == 'base':
                    baseline[case] = records
                else:
                    assert baseline[case] == records, case
                assert sum(fallback.values()) > 0 and sum(fallback.values()) < sum(totals.values())
                results[case] = dict(totals=totals, fallback=fallback, fallback_mnemonics=top,encodings=encodings)
        report[role] = results
    save('census', report)
    save('complete', dict(complete=True, source=meta, cases=len(corpus)))
    removed = sum(f.stat().st_size for f in work.rglob('*') if f.is_file())
assert not work.exists()
save('cleanup', dict(removed=True, bytes=removed))
