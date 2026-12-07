from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import subprocess as sp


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
    (work/"third_party").mkdir()
    (work/"third_party/capstone").symlink_to(src)
    (work/"cmake").mkdir()
    (work/"cmake/NeverDCapstoneCompilerOptions.inc").write_bytes(
        (p/"NeverDCapstoneCompilerOptions.inc").read_bytes())
    (work/"CMakeLists.txt").write_text(f"""cmake_minimum_required(VERSION 3.22)
project(amd64_route_census C CXX)
{(p/'NeverDCapstoneFragment.txt').read_text()}
add_executable(route_probe "{p/'probe.c'}")
target_link_libraries(route_probe PRIVATE capstone_static m)
target_link_options(route_probe PRIVATE LINKER:--wrap=cs_decode_full_insn)
""")
    for name in ('libmvec.py','libmvec.json'):
        (work/name).write_bytes((p/name).read_bytes())
    run("python3","-B",work/"libmvec.py")
    meta_binary=read(work/"libmvec.json")
    binary=work/"libmvec.text"
    assert sha(binary.read_bytes())==meta_binary['text_sha256']
    positions=work/"libmvec.tsv"
    positions.write_text(f"0 {meta_binary['bytes']} {meta_binary['address']}\n")
    corpus={"libmvec-amd64":(binary,positions,"64")}
    save("inputs",meta_binary)
    baseline, report = {}, {}
    for role in ('base',):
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
        assert all(' '+name in symbols for name in ('X86_disasmIterText','X86_disasmIterATT64','__wrap_cs_decode_full_insn'))
        results = {}
        for syntax in ('att','intel'):
            for name, (binary, index, bits) in corpus.items():
                case=name+"/"+syntax
                assert bits == '64'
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
