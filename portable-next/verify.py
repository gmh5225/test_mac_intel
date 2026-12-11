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
    paths=sorted((src/'tests/MC/ARM').rglob('*.yaml'))
    assert len(paths)>10
    for f in paths:
        for match in re.finditer(r'\bbytes:\s*\[([^\]]+)\]',f.read_text()):
            v=bytes(int(x.strip(),0) for x in match[1].split(',') if x.strip())
            if len(v)>=2:
                fixtures.add(v[:min(8,len(v)&~1)])
    for cond in range(16):
        for op in range(16):
            for rd in range(16):
                for rn in range(16):
                    # Sweep every register pair and flag-update bit across both
                    # carry outcomes of the immediate-rotation reader.
                    for flags in range(2):
                        imm=((rd ^ rn ^ op) * 173) & 4095
                        word=(cond<<28)|(1<<25)|(op<<21)|(flags<<20)|(rn<<16)|(rd<<12)|imm
                        fixtures.add(word.to_bytes(4,'little'))
        for kind in range(2):
            for offset in (0,1,2,3,0x54321,0x7fffff,0x800000,0xfffffd,0xffffff):
                word=(cond<<28)|(5<<25)|(kind<<24)|offset
                fixtures.add(word.to_bytes(4,'little'))
    for halfword in range(0,65536,5):
        fixtures.add(halfword.to_bytes(2,'little'))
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
            arches=['ARM'] if profile!='mixed' else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
                 '-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
                 '-DCMAKE_POSITION_INDEPENDENT_CODE=ON',
                 '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
                 '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_DIET='+diet,
                 '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF',
                 *['-DCAPSTONE_'+arch+'_SUPPORT=ON' for arch in arches], '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
            config=(build/'compile_commands.json').read_text()
            active='ARM_MIXED_A32_SCAN' in config
            assert active == (profile=='mixed' and stage=='entry' and platform.machine()=='x86_64')
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            lib,=build.rglob('libcapstone.a')
            options=[]
            if profile=='mixed' and platform.machine()=='x86_64':
                run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
                helper, = build.rglob('libcapstone_x86_printer_access.a')
                options=[helper,'-Wl,--wrap=cs_option',
                         '-Wl,-T,'+str(src/'arch/X86/X86PrinterAccess.ld')]
            bridge=p/'option-bridge.c'
            run('clang','-shared','-I',src/'include',bridge,
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',
                *options,'-lm','-o',work/(stage+'.so'))
            if profile=='mixed' and platform.machine()=='x86_64':
                symbol_table=get('nm','--defined-only',work/(stage+'.so'))
                assert '__wrap_cs_option' in symbol_table
                assert ('getA32ScanInstruction' in symbol_table)==(stage=='entry')
        exe=work/'pair'
        run('clang++','-O2','-std=c++17','-I',src/'include',p/'pairs.cpp','-ldl','-o',exe)
        results={}
        for line in get(exe,work/'base.so',work/'entry.so',work/'input.txt').splitlines():
            mode,attempted,accepted=map(int,line.split())
            assert attempted==len(fixtures)*24 and accepted>0 and mode not in results
            results[mode]=[attempted,accepted]
        assert len(results)==6
        save('modes-'+profile,dict(isa=platform.machine(),source=source,paths=paths,cases=len(fixtures),modes=results))
    removed=sum(x.stat().st_size for x in work.rglob('*') if x.is_file())
assert not work.exists()
save('cleanup',dict(removed=True,bytes=removed))
