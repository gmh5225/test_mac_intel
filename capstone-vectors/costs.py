import math
import os
import platform
import random
import subprocess as sp

def measure(work, runner, save):
    engines = ('private','fast','capstone')
    tags = [(*key, engine) for key in work for engine in engines]
    host = platform.machine()
    prefix = ['setarch', host, '-R', str(runner)]
    samples = {}
    def run(tag, repetitions):
        binary, index, bits, records = work[tag[:3]]
        line = sp.check_output([*prefix, tag[3], tag[1], str(repetitions), binary, index, bits], text=True)
        row = list(map(int, line.split()))
        assert len(row) == 6 and min(row[:2]) > 0 and row[2:4] == [records*repetitions, 0], (tag, row)
        return row
    mask = (1<<64)-1
    for tag in tags:
        once = run(tag, 1)
        n = max(2, math.ceil(55000000/once[0]))
        example = run(tag, n)
        assert example[5] == n*once[5]&mask
        samples[tag] = dict(repetitions=n, once=once[2:], expected=example[2:], timings=[])
    for name, mode, group in work:
        assert len({tuple(samples[name,mode,group,e]['once'][:3]) for e in engines}) == 1
        for e in engines:
            def value(g):
                return samples[name,mode,g,e]['once'][3]
            assert value('whole') == value('split') == (value('direct')+value('generic'))&mask, (name,mode,e)
    seed = host + os.environ['GITHUB_RUN_ID']
    rng = random.Random(seed)
    for i in range(19):
        order = tags.copy()
        rng.shuffle(order)
        for tag in order:
            v = samples[tag]
            row = run(tag, v['repetitions'])
            assert row[2:] == v['expected']
            v['timings'].append(row[:2])
    save('timings', {'/'.join(key):v for key,v in samples.items()})
    save('complete', dict(rows=len(tags), blocks=19, host=host, seed=seed,
                          cpu=sp.check_output(['lscpu'],text=True), runners=list(engines)))

