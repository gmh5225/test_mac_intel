from collections import Counter, defaultdict
from pathlib import Path
import hashlib
import json
import os
import platform
import re
import subprocess as sp

from costs import parse
from lines import category, map_lines
from sites import capture, describe, fields


def group(r, w, base, build, lib, ice_lib, flags, save, manifest, cases):
    reference = json.loads((r/'record-reference.json').read_bytes())
    exe = w/'runner'
    sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
    assert platform.machine() == 'x86_64'
    assert sha(exe) == reference['score_program'] and sha(lib) == reference['archive']
    control = json.loads((r/'source.json').read_bytes())['base']
    assert sp.check_output(['git', '-C', base, 'write-tree'], text=True).strip() == control['tree']
    info = describe(exe)
    asm = info[0]
    evidence, lines = {}, {}
    for source, name in [('X86Sse64Output.c','tryOutput64'),('X86Vex32Output.c','tryOutput32')]:
        proof, mapping = map_lines(w,build,lib,exe,asm,source,name)
        assert set(proof)=={name} and not (set(mapping)&set(lines))
        evidence.update(proof)
        lines.update(mapping)
    save('line-proof', evidence)
    epoch = w/'epochs.so'
    sp.run(['clang', '-std=c11', '-shared', '-fPIC', '-O2', r/'epoch.c', '-ldl', '-o', epoch], check=True)
    pcs = {pc for pc, (_, owner, _) in asm.items() if owner in evidence}
    assert pcs
    rows = {}
    for case in ('libmvec-amd64', 'openssl-ifma', 'jpeg-avx2-i386', 'putty-32-0.85', 'putty-64-0.85'):
        _, data, index, bits = cases[case+'/0']
        for mode in ('1','2'):
            for api in ('capstone', 'private'):
                counts, captures, oracles = [], [], []
                for n in (1, 2):
                    args = [exe, api, mode, str(n), data, index, bits]
                    want = list(map(int, sp.check_output(args, text=True).split()))[2:]
                    profile = w/'one.profile'
                    job = sp.run(['valgrind', '--tool=callgrind', '--instr-atstart=no', '--dump-instr=yes',
                                  '--dump-line=no', '--compress-strings=no', '--compress-pos=no', '--cache-sim=yes',
                                  '--branch-sim=yes', '--callgrind-out-file=' + str(profile), *args],
                                 capture_output=True, text=True, env=dict(os.environ, LD_PRELOAD=str(epoch)), timeout=600)
                    assert job.returncode == 0 and 'decoder-profile-edges=2' in job.stderr, job.stderr[-1200:]
                    assert list(map(int, job.stdout.split()))[2:] == want
                    bias = int(re.search('main-load-bias=([0-9a-f]+)', job.stderr)[1], 16)
                    dump = profile.with_name(profile.name+'.1')
                    counts.append(parse(dump, exe))
                    samples, calls, _, owners, unresolved = capture(dump, exe, info, bias)
                    captures.append(({pc: samples[pc] for pc in pcs if pc in samples}, calls, owners, unresolved))
                    oracles.append(want)
                    dump.unlink()
                    profile.unlink()
                assert oracles[1][:2] == [v*2 for v in oracles[0][:2]] and oracles[0][0] > 0
                (ta, fa, ea), (tb, fb, eb) = counts
                (xa, ca, oa, ua), (xb, cb, ob, ub) = captures
                total = {k: tb[k] - ta[k] for k in ta}
                own = {f: {k: fb[f][k] - fa[f][k] for k in fields} for f in fa.keys() | fb.keys()}
                assert sum(z['Ir'] for z in own.values()) == total['Ir']
                edges = {k: eb[k]-ea[k] for k in ea.keys() | eb.keys()
                         if eb[k] > ea[k] and any(s in k for s in ('cs_decode_full_insn','tryOutput64', 'tryOutput32', 'X86_decodeOutputMiss', 'writeVex2Output64'))}
                by_category = defaultdict(Counter)
                pc_rows = []
                for pc in sorted(xa.keys() | xb.keys()):
                    left, right = xa.get(pc, {}), xb.get(pc, {})
                    delta = {k: right.get(k, 0)-left.get(k, 0) for k in fields}
                    if not delta['Ir']: continue
                    assert delta['Ir'] > 0
                    frames = lines.get(pc, [])
                    label = category(frames)
                    by_category[label].update(delta)
                    start, owner, instruction = asm[pc]
                    pc_rows.append(dict(owner=owner, offset=hex(pc-start), instruction=instruction, frames=frames,
                                        category=label, events=delta))
                focused = sum(item['Ir'] for item in by_category.values())
                assert focused == sum(ob[name]-oa[name] for name in evidence)
                top = sorted(own, key=lambda k: -own[k]['Ir'])[:32]
                rows['/'.join((case, mode, api))] = dict(oracle=oracles, totals=total, by_category=dict(by_category),
                    focused=focused, functions={k:own[k] for k in top}, calls=edges, pcs=pc_rows,
                    unresolved={k:ub[k]-ua[k] for k in set(ua)|set(ub) if k in evidence and ub[k]!=ua[k]})
                save('output-cost', rows)
    assert len(rows) == 20
    save('complete', dict(complete=True, source=control, archive=sha(lib), executable=sha(exe), iced=manifest['iced_revision']))

