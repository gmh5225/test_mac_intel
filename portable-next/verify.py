from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import platform
import subprocess as sp

p = Path(__file__).resolve().parent
src = p.parent/'source'
out = p.parent/'evidence'
out.mkdir(exist_ok=True)
meta = json.loads((p/'source.json').read_bytes())
get = lambda *args: sp.check_output(args, text=True)
run = lambda *args: sp.run(args, check=True)
sha = lambda data: hashlib.sha256(data).hexdigest()
assert get('git', '-C', src, 'rev-parse', 'HEAD').strip() == meta['base']['commit']


def save(name, data):
    (out/(name+'.json')).write_text(json.dumps(data,indent=2)+'\n')


def object_layout(library, path):
    path.write_bytes(sp.check_output(['ar','p',library,path.name]))
    symbols = {}
    for line in get('nm','-S','--defined-only','--format=posix',path).splitlines():
        name, kind, *ranges = line.split()
        if kind in ('T','t') and len(ranges)==2:
            symbols[name] = [int(value,16) for value in ranges]
    sections = {}
    for line in get('objdump','-h',path).splitlines():
        cells = line.split()
        if len(cells) >= 7 and cells[0].isdigit():
            sections[cells[1]] = int(cells[2],16)
    path.unlink()
    return dict(symbols=symbols, sections=sections)


with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as directory:
    build = Path(directory)
    opts = ['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
            '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
            '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF',
            '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
    opts += [f'-DCAPSTONE_{arch}_SUPPORT=ON' for arch in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')]
    run('cmake','-S',src,'-B',build,'-G','Ninja',*opts)
    result = {}
    for role,node in meta.items():
        run('git','-C',src,'read-tree','--reset','-u','HEAD')
        patch = p/(role+'.patch')
        assert sha(patch.read_bytes()) == node['sha256']
        if patch.stat().st_size:
            run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree').strip() == node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        library, = build.rglob('libcapstone.a')
        result[role] = {name:object_layout(library,build/(name+'Mapping.c.o'))
                        for name in ('Mips','PPC')}
    save('objects',result)
    save('complete',dict(complete=True,source=meta,isa=platform.machine(),tests=1))
    removed = sum(f.stat().st_size for f in build.rglob('*') if f.is_file())
assert not build.exists()
save('cleanup',dict(removed=True,bytes=removed))
