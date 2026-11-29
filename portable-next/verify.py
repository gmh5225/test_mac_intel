from pathlib import Path
import hashlib
import json
import os
import shutil
import subprocess as sp
import sys
import tempfile

r = Path(__file__).resolve().parent
source = r.parent / 'source'
evidence = r.parent / 'evidence'
evidence.mkdir(exist_ok=True)
manifest = json.loads((r / 'array-variants.json').read_bytes())
profile = os.environ['SCAN_PROFILE']
work = Path(tempfile.mkdtemp())
build = work / 'build'

def get(*args):
    return sp.check_output(args, text=True).strip()

def git(*args):
    return get('git', '-C', source, *args)

def run(*args):
    sp.run(args, check=True)

def save(key, value):
    (evidence / (key + '.json')).write_text(json.dumps(value, indent=2) + '\n')

def compile_driver(shared):
    flags = ['-I' + str(source / 'tests/unit'), '-I' + str(source / 'tests/unit/include')]
    mode = 'shared' if shared else 'static'
    if os.name == 'nt':
        exe = (build if shared else work) / ('driver-' + mode + '.exe')
        lib = build / ('capstone.lib' if shared else 'capstone_static.lib')
        crt = '/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (build / 'CMakeCache.txt').read_text() else '/MD'
        run('cl', '/nologo', '/std:c11', '/O2', crt, *['/I' + flag[2:] for flag in flags],
            r / 'array-api.c', lib, '/Fo:' + str(work / 'array-api.obj'), '/Fe:' + str(exe))
    else:
        exe = work / ('driver-' + mode)
        suffix = 'dylib' if sys.platform == 'darwin' else 'so'
        lib = build / (('libcapstone.' + suffix) if shared else 'libcapstone.a')
        run('gcc' if profile == 'gcc' else 'clang', '-std=c11', '-O2', *flags, r / 'array-api.c',
            lib, '-Wl,-rpath,' + str(build), '-o', exe)
    return exe

try:
    assert git('rev-parse', 'HEAD') == manifest['base']
    active = profile == 'clang' and sys.platform == 'linux'
    six = profile in ('gcc', 'clang')
    archs = ['X86','ARM','AARCH64','MIPS','PPC','RISCV'] if six else ['X86','PPC']
    flags = ['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF', *['-DCAPSTONE_' + a + '_SUPPORT=ON' for a in archs],
             '-DCMAKE_BUILD_TYPE=Release', '-DCAPSTONE_BUILD_MACOS_THIN=ON', '-DCAPSTONE_BUILD_CSTEST=ON',
             '-DCAPSTONE_BUILD_CSTOOL=OFF', '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',
             '-DCAPSTONE_BUILD_STATIC_LIBS=ON', '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',
             '-DCAPSTONE_BUILD_SHARED_LIBS=' + ('OFF' if active else 'ON')]
    flags += {'gcc':['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],
              'clang':['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],
              'diet':['-DCAPSTONE_BUILD_DIET=ON'], 'reduced':['-DCAPSTONE_X86_REDUCE=ON'],
              'noatt':['-DCAPSTONE_X86_ATT_DISABLE=ON'], 'full':[]}[profile]
    units = ['api', 'instruction_bytes', 'x86_buffer_bounds', 'text_option', 'x86_reg_access']
    if six:
        units += ['arm_reg_access','aarch64_scan','mips_scan','riscv_reg_access','detail_views']
    run('cmake','-G','Ninja','-S',source,'-B',build,*flags)
    results = {}
    for tag in ('base','owned','default-free','isolated'):
        if tag != 'base':
            spec = manifest[tag]
            git('restore', '--source=HEAD', '--staged', '--worktree', '--', '.')
            name = tag + '.patch'
            blob = sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/' + name])
            assert spec['parent'] == manifest['base'] and hashlib.sha256(blob).hexdigest() == spec['sha256']
            patch = work / name
            patch.write_bytes(blob)
            git('apply', '--index', patch)
            assert git('write-tree') == spec['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static',
            *([] if active else ['capstone_shared']), *units)
        proc = sp.run(['ctest','--test-dir',build,'--output-on-failure','--no-tests=error',
                       '-R', '^unit_(' + '|'.join(units) + ')$'], text=True, capture_output=True)
        (evidence / (tag + '-ctest.txt')).write_text(proc.stdout + proc.stderr)
        assert proc.returncode == 0 and all('unit_' + name in proc.stdout for name in units), (proc.stdout,proc.stderr)
        commands = json.loads((build / 'compile_commands.json').read_bytes())
        selection = [c for c in commands if Path(c['file']).name == 'X86BatchArray.c']
        assert bool(selection) == (tag == 'isolated' and active), (tag,profile,len(selection))
        stage = {}
        for shared in ([False] if active else [False,True]):
            exe = compile_driver(shared)
            tests = {key:sp.run([exe,key],check=False).returncode for key in ('shrink','truncated','grow','callback')}
            leak = int(tag in ('base','isolated'))
            assert tests == {'shrink':leak, 'truncated':leak, 'grow':leak, 'callback':0}, (profile,tag,shared,tests)
            stage['shared' if shared else 'static'] = tests
        results[tag] = dict(tests=stage, unit_tests=units, active_array=bool(selection),tree=git('write-tree'))
        save('config-results',results)
    save('complete',dict(complete=True,source=manifest,profile=profile,active=active,
                         system=sys.platform,archs=archs,stages=results))
finally:
    n = sum(p.stat().st_size for p in work.rglob('*') if p.is_file() and not p.is_symlink())
    shutil.rmtree(work)
    save('cleanup',dict(removed=not work.exists(),bytes=n))

