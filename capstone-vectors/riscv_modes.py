from fixed_program import FixedProgram
import hashlib
import json
import math
import os
import random
import subprocess as sp

def measure(r, w, save, host):
    readers = FixedProgram(w, 'options', save)
    labels = [t + suffix for t in ('base', 'entry', 'records') for suffix in ('', '-copy')]
    inputs = json.loads((r / 'riscv-mode-inputs.json').read_bytes())
    results = {}
    for command in ('cat','cp','ls'):
        key = 'riscv64-' + command
        path = w / (key + '.text')
        assert hashlib.sha256(path.read_bytes()).hexdigest()==inputs[key]['text']
        start = inputs[key]['address']
        for mode in (3,4,5,6,7):
            def visit(label, repeats):
                text = sp.check_output(['setarch', host, '-R', readers.select(label), 'riscv64', path, str(mode), str(repeats), str(start)], text=True)
                score = list(map(int, text.split()))
                assert len(score)==6 and min(score[:3])>0
                return score
            warm = [visit(tag,1) for tag in labels]
            assert all(v[2:]==warm[0][2:] for v in warm)
            repeats = max(1,math.ceil(8e6/min(v[0] for v in warm)))
            truth = visit('base',repeats)[2:]
            blocks = []
            name = key+'/'+str(mode)
            rng = random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+name)
            for _ in range(19):
                rng.shuffle(labels)
                block = {}
                for tag in labels+labels[::-1]:
                    value = visit(tag,repeats)
                    assert value[2:]==truth
                    sums = block.setdefault(tag,[0,0])
                    for i in (0,1):
                        sums[i] += value[i]
                blocks.append(block)
            results[name] = dict(reps=repeats,one=warm[0][2:],expected=truth,blocks=blocks)
            save('riscv-modes',results)

