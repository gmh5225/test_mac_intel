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
get = lambda *args: sp.check_output(args,text=True).strip()
run = lambda *args: sp.run(args,check=True)
sha = lambda data: hashlib.sha256(data).hexdigest()
assert get('git','-C',src,'rev-parse','HEAD') == meta['checkout']


def save(name, data):
    (out/(name+'.json')).write_text(json.dumps(data,indent=2)+'\n')


with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as directory:
    work = Path(directory)
    results = {}
    for config in ('Release','Debug'):
        rows = {}
        build = work/config
        opts = ['-DCMAKE_BUILD_TYPE='+config,'-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
                '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
                '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF',
                '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
        opts += [f'-DCAPSTONE_{arch}_SUPPORT=ON' for arch in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')]
        for stage,node in meta['variants'].items():
            run('git','-C',src,'read-tree','--reset','-u','HEAD')
            patch = p/(stage+'.patch')
            assert sha(patch.read_bytes()) == node['sha256']
            if patch.stat().st_size:
                run('git','-C',src,'apply','--index',patch)
            assert get('git','-C',src,'write-tree') == node['tree']
            run('cmake','-S',src,'-B',build,'-G','Ninja',*opts)
            run('cmake','--build',build,'--parallel','4','--target','capstone_static')
            targets = list(build.rglob('libcapstone.a')) + list(build.rglob('libcapstone_x86_printer_access.a'))
            rows[stage] = dict(archive={path.name:sha(path.read_bytes()) for path in targets}, debug_fallback=None)
            library, = build.rglob('libcapstone.a')
            member = 'X86VectorFallback64.c.o'
            if member in get('ar','t',library).splitlines():
                obj = work/member
                obj.write_bytes(sp.check_output(['ar','p',library,member]))
                run('objcopy','--strip-debug','--remove-section=.comment',obj)
                rows[stage]['debug_fallback'] = sha(obj.read_bytes())
                obj.unlink()
        results[config] = rows
        save('byte-proof',results)
    assert results['Release']['measured'] == results['Release']['record']
    assert results['Debug']['base']['debug_fallback'] == results['Debug']['record']['debug_fallback']
    if platform.machine() == 'x86_64':
        assert results['Debug']['base']['debug_fallback'] != results['Debug']['measured']['debug_fallback']
    save('complete',dict(complete=True,source=meta,isa=platform.machine(),tests=1))
    removed = sum(f.stat().st_size for f in work.rglob('*') if f.is_file())
assert not work.exists()
save('cleanup',dict(removed=True,bytes=removed))
