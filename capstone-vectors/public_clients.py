"""Measure archive extraction and whole-section throughput for clients that reference only public Capstone symbols."""
from pathlib import Path
import hashlib, json, math, os, platform, random, re, shutil, subprocess
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram

def link(root, work, source, archive, flags, stage, save):
    exe = work / ('api-' + stage)
    mapfile = exe.with_suffix('.map')
    subprocess.run(['clang++', '-O3', '-std=c++17', '-I', source / 'include',
                    root / 'public-only.cpp', '-Wl,-Map=' + str(mapfile),
                    *(['-Wl,--undefined=X86_disasmIterText'] if stage in ('entry','forced-records') else []),
                    archive, *flags, '-o', exe], check=True)
    header = mapfile.read_text().split('Discarded input sections')[0]
    members = list(dict.fromkeys(re.findall(r'(?m)^\S*libcapstone\.a\(([^) ]+\.o)\)',header)))
    assert len(members) > 25 and 'X86DisassemblerDecoder.c.o' in members
    with exe.open('rb') as file:
        elf = ELFFile(file)
        text_size = sum(section['sh_size'] for section in elf.iter_sections() if section['sh_flags'] & 4)
    shutil.copyfile(exe, work / ('api-' + stage + '-copy'))
    save('api-members-' + stage, dict(members=members, executable_bytes=text_size,
                                     sha256=hashlib.sha256(exe.read_bytes()).hexdigest()))

def compare(work, cases, save, stages):
    target = FixedProgram(work, 'api', save)
    affinity = ['setarch',platform.machine(),'-R']
    times = {}
    for name in ('putty-32-0.85','libmvec-amd64','jpeg-avx2-i386'):
        _, file, index, bits = cases[name + '/0']
        spans = [tuple(map(int, line.split())) for line in index.read_text().splitlines()]
        start, = {address - off for off, length, address in spans}
        assert start >= 0
        target_arch = {'64':'amd64','32':'i386'}[bits]
        for mode in ('0','1','2'):
            tags = [s+c for s in stages for c in ('','-copy')]
            def run(tag, repeats):
                row = subprocess.check_output([*affinity,target.select(tag),target_arch,file,mode,str(repeats),str(start)],text=True)
                ticks = list(map(int,row.split()))
                assert len(ticks)==6 and min(ticks[:2])>0 and ticks[2]>0
                return ticks
            once = [run(s,1) for s in tags]
            assert len({tuple(v[2:]) for v in once})==1
            reps = max(1, math.ceil(9e6 / min(v[0] for v in once)))
            checks = run('base',reps)[2:]
            rng = random.Random('shared public client '+name+mode+platform.node()+os.environ['GITHUB_RUN_ID'])
            blocks = []
            for _ in range(23):
                rng.shuffle(tags); cell = {}
                for tag in tags + tags[::-1]:
                    values = run(tag,reps)
                    assert values[2:]==checks,(name,mode,tag,checks,values)
                    pair = cell.setdefault(tag,[0,0])
                    pair[0] += values[0]; pair[1] += values[1]
                blocks.append(cell)
            times[name+'/'+mode] = dict(once=once[0][2:],reps=reps,checks=checks,address=start,bytes=file.stat().st_size,blocks=blocks)
            save('api-only-times', times)
