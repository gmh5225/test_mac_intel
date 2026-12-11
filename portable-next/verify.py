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
    paths = sorted((src/'tests/MC/AArch64').rglob('*.yaml'))
    assert len(paths) > 100
    for file in paths:
        for match in re.finditer(r'\bbytes:\s*\[([^\]]+)\]', file.read_text()):
            data = bytes(int(part.strip(), 0) for part in match[1].split(',') if part.strip())
            for index in range(0, len(data)-3, 4):
                fixtures.add(data[index:index+4])

    fields = (0, 1, 2, 0x15, 0x100, 0x3ff, 0x7ff, 0x800, 0xffe, 0xfff)
    for cls in range(8):
        for shift in range(2):
            for rn in range(32):
                for rd in range(32):
                    for imm in fields:
                        word = 0x11000000 | cls << 29 | shift << 22 | imm << 10 | rn << 5 | rd
                        fixtures.add(word.to_bytes(4, 'little'))
    for top, width in ((0x14000000, 26), (0x94000000, 26)):
        mask = (1 << width)-1
        for imm in (*fields, mask, mask >> 1, (mask >> 1)+1, *[1 << bit for bit in range(width)]):
            fixtures.add((top | imm).to_bytes(4, 'little'))
    for top in (0x10000000, 0x90000000, 0x34000000, 0x35000000, 0xb4000000, 0xb5000000):
        for reg in range(32):
            for imm in (*fields, 0x3ffff, 0x40000, 0x7ffff, *[1 << bit for bit in range(19)]):
                fixtures.add((top | imm << 5 | reg).to_bytes(4, 'little'))
                if top in (0x10000000, 0x90000000):
                    fixtures.add((top | 3 << 29 | imm << 5 | reg).to_bytes(4, 'little'))
    # Exercise neighboring major opcodes and fallback, including illegal words.
    state = 0x12345678
    for _ in range(16384):
        state = (state * 1664525 + 1013904223) & 0xffffffff
        fixtures.add(state.to_bytes(4, 'little'))
    return fixtures, len(paths)

with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as name:
    work=Path(name)
    fixtures,paths=prepare()
    (work/'input.txt').write_text(''.join(x.hex()+'\n' for x in sorted(fixtures)))
    for profile,diet in (('full','OFF'), ('diet','ON'), ('mixed','OFF')):
        for stage in ('base','entry'):
            run('git','-C',src,'read-tree','--reset','-u','HEAD')
            proof=source[stage]
            patch=p/(stage+'.patch')
            assert hashlib.sha256(patch.read_bytes()).hexdigest()==proof['sha256']
            if patch.stat().st_size:
                run('git','-C',src,'apply','--index',patch)
            assert get('git','-C',src,'write-tree')==proof['tree']
            build=work/('build-'+profile)
            arches=['AARCH64'] if profile!='mixed' else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
                 '-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
                 '-DCMAKE_POSITION_INDEPENDENT_CODE=ON',
                 '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
                 '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_DIET='+diet,
                 '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF',
                 *['-DCAPSTONE_'+arch+'_SUPPORT=ON' for arch in arches], '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
            config=(build/'compile_commands.json').read_text()
            active='CAPSTONE_AARCH64_MIXED_SCAN' in config
            assert active == (profile=='mixed' and stage=='entry' and platform.machine()=='x86_64')
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            lib,=build.rglob('libcapstone.a')
            options=[]
            if profile=='mixed' and platform.machine()=='x86_64':
                run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
                helper, = build.rglob('libcapstone_x86_printer_access.a')
                options=[helper,'-Wl,--wrap=cs_option','-Wl,--wrap=X86_get_insn_id',
                         '-Wl,-T,'+str(src/'arch/X86/X86PrinterAccess.ld')]
            bridge=p/'option-bridge.c'
            run('clang','-shared','-I',src/'include',bridge,
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',
                *options,'-lm','-o',work/(stage+'.so'))
            if profile=='mixed' and platform.machine()=='x86_64':
                symbol_table=get('nm','--defined-only',work/(stage+'.so'))
                assert '__wrap_cs_option' in symbol_table
                assert ('getA64ScanInstruction' in symbol_table)==(stage=='entry')
        exe=work/'pair'
        run('clang++','-O2','-std=c++17','-I',src/'include',p/'pairs.cpp','-ldl','-o',exe)
        results={}
        for line in get(exe,work/'base.so',work/'entry.so',work/'input.txt').splitlines():
            mode,attempted,accepted=map(int,line.split())
            assert attempted==len(fixtures)*35 and accepted>0 and mode not in results
            results[mode]=[attempted,accepted]
        assert len(results)==4
        save('modes-'+profile,dict(isa=platform.machine(),source=source,paths=paths,cases=len(fixtures),modes=results))
    removed=sum(x.stat().st_size for x in work.rglob('*') if x.is_file())
assert not work.exists()
save('cleanup',dict(removed=True,bytes=removed))
