from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import platform
import re
import subprocess as sp

p = Path(__file__).resolve().parent
src = p.parent/'source'
out = p.parent/'evidence'
out.mkdir(exist_ok=True)
read = lambda f: json.loads(f.read_bytes())
get = lambda *a: sp.check_output(a,text=True).strip()
run = lambda *a: sp.run(a,check=True)
save = lambda name,x: (out/(name+'.json')).write_text(json.dumps(x,indent=2)+'\n')
source = read(p/'source.json')
assert get('git','-C',src,'rev-parse','HEAD')==source['base']['commit']

def prepare():
    fixtures = set()
    paths = sorted((src/'tests/MC/PowerPC').glob('*.yaml')) + [src/'tests/details/ppc.yaml']
    for f in paths:
        txt=f.read_text()
        matches=list(re.finditer(r'\bbytes:\s*\[([^\]]+)\]',txt))
        for i,match in enumerate(matches):
            trailer = txt[match.end():matches[i+1].start() if i+1<len(matches) else len(txt)]
            cells = [x.strip() for x in match[1].split(',') if x.strip()]
            data = bytes(int(x,0) for x in cells)
            words = [data[k:k+4] for k in range(0,len(data)-3,4)]
            if 'CS_MODE_LITTLE_ENDIAN' in trailer.split('expected:')[0]:
                words = [word[::-1] for word in words]
            fixtures.update(words)
            fixtures.update(a+b for a,b in zip(words,words[1:]))
    assert len(fixtures)>1000
    state = 0x3141592
    # Sweep all major opcodes, use every selector bit and explicitly pair
    # prefixes with both extension and ordinary instruction words.
    for major in range(64):
        for subopcode in range(1024):
            state = (state * 1664525 + 1013904223) & 0xffffffff
            word = (major << 26) | (state & 0x03fff800) | (subopcode << 1) | (state & 1)
            data = word.to_bytes(4,'big')
            fixtures.add(data)
            if subopcode % 8 == 0:
                prefix = (0x04000000 | (state & 0x03ffffff)).to_bytes(4,'big')
                fixtures.add(prefix+data)
                if major != 1:
                    fixtures.add(data+prefix)
    return fixtures, len(paths)

with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as name:
    work=Path(name)
    fixtures,paths=prepare()
    (work/'input.txt').write_text(''.join(x.hex()+'\n' for x in sorted(fixtures)))
    for stage in ('base','entry'):
        run('git','-C',src,'read-tree','--reset','-u','HEAD')
        proof=source[stage]
        patch=p/(stage+'.patch')
        assert hashlib.sha256(patch.read_bytes()).hexdigest()==proof['sha256']
        if patch.stat().st_size:
            run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==proof['tree']
        build=work/'build'
        run('cmake','-S',src,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
             '-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
             '-DCMAKE_POSITION_INDEPENDENT_CODE=ON',
             '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
             '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_PPC_SUPPORT=ON',
             '-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_AARCH64_SUPPORT=ON',
             '-DCAPSTONE_MIPS_SUPPORT=ON','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_RISCV_SUPPORT=ON',
             '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',
             '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF')
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        cmds=read(build/'compile_commands.json')
        command,=(r['command'] for r in cmds if r['file'].endswith('/PPCDisassembler.c'))
        assert ('CAPSTONE_PPC_PRIMARY_DISPATCH' in command)==(stage=='entry' and platform.machine()=='x86_64')
        lib,=build.rglob('libcapstone.a')
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',work/(stage+'.so'))
    exe=work/'pair'
    run('clang++','-O2','-std=c++17','-I',src/'include',p/'pairs.cpp','-ldl','-o',exe)
    results={}
    for line in get(exe,work/'base.so',work/'entry.so',work/'input.txt').splitlines():
        mode,attempted,accepted=map(int,line.split())
        assert attempted==len(fixtures)*20 and accepted>0 and mode not in results
        results[mode]=[attempted,accepted]
    assert len(results)==36
    save('modes',dict(isa=platform.machine(),source=source,paths=paths,cases=len(fixtures),modes=results))
    removed=sum(x.stat().st_size for x in work.rglob('*') if x.is_file())
assert not work.exists()
save('cleanup',dict(removed=True,bytes=removed))
