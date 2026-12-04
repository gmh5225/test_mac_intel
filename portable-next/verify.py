from pathlib import Path
import hashlib, json, os, platform, shutil, subprocess as sp, sys, tempfile, zlib

r = Path(__file__).resolve().parent
repo = r.parent
source = repo / 'source'
evidence = repo / 'evidence'
evidence.mkdir(exist_ok=True)
read = lambda path: json.loads(path.read_bytes())
manifest = read(r / 'source.json')
profile = os.environ['SCAN_PROFILE']
host = platform.machine()
linux = sys.platform.startswith('linux')
def get(*args):
    return sp.check_output(args, text=True).strip()
def run(*args):
    sp.run(args, check=True)
def save(name, value):
    (evidence / (name + '.json')).write_text(json.dumps(value, indent=2) + '\n')
def blob(filename):
    return sp.check_output(['git', '-C', repo, 'cat-file', 'blob', 'HEAD:portable-next/' + filename])
def digest(data):
    return hashlib.sha256(data).hexdigest()

assert get('git', '-C', source, 'rev-parse', 'HEAD') == manifest['checkout']
fixtures = read(r / 'fixtures.json')
packed = blob('x86-text.zlib')
assert digest(packed) == fixtures['packed_sha256']
results = {}
temporary = Path(tempfile.mkdtemp())
guards = {}
generator = {}
try:
    sample = temporary / 'functions'
    sample.write_bytes(zlib.decompress(packed))
    assert digest(sample.read_bytes()) == fixtures['sha256']
    profiles = dict(full=[], clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],
                    gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],
                    reduced=['-DCAPSTONE_X86_REDUCE=ON'], diet=['-DCAPSTONE_BUILD_DIET=ON'],
                    noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])
    common = ['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF',
              '-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF',
              '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',*profiles[profile]]
    for tag, stage in manifest['stages'].items():
        patch = blob(tag + '.patch')
        assert digest(patch) == stage['sha256'] and get('git','-C',source,'write-tree') == stage['from_tree']
        sp.run(['git','-C',source,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',source,'write-tree') == stage['tree']
        results[tag] = {}
        for shape in (('solo-static','solo-shared','mixed-static','mixed-shared') if linux else ('solo-static','solo-shared')):
            build = temporary / shape
            static = shape.endswith('static')
            architectures = ['X86'] if shape.startswith('solo') else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-G','Ninja','-S',source,'-B',build,*common,
                '-DCAPSTONE_BUILD_STATIC_LIBS=' + ('ON' if static else 'OFF'),
                '-DCAPSTONE_BUILD_SHARED_LIBS=' + ('OFF' if static else 'ON'),
                *['-DCAPSTONE_' + a + '_SUPPORT=ON' for a in architectures])
            kind = 'static' if static else 'shared'
            run('cmake','--build',build,'--parallel','4','--target','capstone_' + kind)
            commands = read(build / 'compile_commands.json')
            units = sorted(Path(c['file']).name for c in commands if 'X86_I386_SHARED_IMMEDIATE' in c['command'])
            active = linux and host == 'x86_64' and profile == 'clang' and shape == 'mixed-static'
            assert units == (['X86MemoryFallback32.c','X86RegisterFallback32.c'] if active else []), (profile, shape, units)
            if os.name == 'nt':
                path = build / ('records-' + kind + '.exe')
                lib = build / 'capstone.lib'
                runtime = '/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (build / 'CMakeCache.txt').read_text() else '/MD'
                run('cl','/nologo','/std:c11','/O2',runtime,'/I' + str(source / 'include'),r / 'x86-records.c',
                    lib,'/Fo:' + str(temporary / 'records.obj'),'/Fe:' + str(path))
            else:
                path = temporary / ('records-' + kind)
                lib = build / ('libcapstone.a' if static else 'libcapstone.dylib' if sys.platform == 'darwin' else 'libcapstone.so')
                run('gcc' if profile == 'gcc' else 'clang','-std=c11','-O2','-I',source / 'include',r / 'x86-records.c',
                    lib,'-lm','-Wl,-rpath,' + str(build),'-o',path)
            totals = list(map(int,get(path,sample).split()))
            assert len(totals) == 4 and totals[0] > 70000 and min(totals[:3]) > 0
            if tag != 'base':
                assert totals == results['base'][shape]['records']
            if active:
                output = temporary / (tag + '.so')
                run('clang','-shared','-fPIC','-O2','-I',source / 'include',r / 'export.c',
                    '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',output)
                if tag != 'base':
                    test = temporary / 'guard'
                    run('clang++','-std=c++17','-O2','-I',source / 'include',r / 'guard.cpp','-ldl','-o',test)
                    guards[tag] = list(map(int,get(test,temporary / 'base.so',output).split()))
                    assert guards[tag] == [20938752,10219264], guards
                    if tag == 'combo':
                        run('clang++','-std=c++17','-O2','-I',source / 'include',r / 'amd64-guard.cpp','-ldl','-o',test)
                        guards['amd64'] = list(map(int,get(test,temporary / 'base.so',output).split()))
                        assert guards['amd64'] == [20758528,7809216]
                    exe = temporary / 'generate'
                    run('clang++','-std=c++17','-O2','-I',source / 'include',source / 'suite/synctools/x86_simple_output.cpp',lib,'-lm','-o',exe)
                    generated = sp.check_output([exe])
                    assert generated == (source / 'arch/X86/X86GenSimpleOutput.inc').read_bytes()
                    generator[tag] = {'plans':digest(generated)}
                    for flag,file in [('indirect-memory','X86GenIndirectMemory.inc'),('indirect64','X86GenIndirect64Output.inc')]:
                        generated = sp.check_output([exe,'--'+flag])
                        assert generated == (source/'arch/X86'/file).read_bytes()
                        generator[tag][flag] = digest(generated)
            results[tag][shape] = dict(records=totals,units=units)
        save('verified-' + tag, results[tag])
    save('complete',dict(complete=True,source=manifest,host=host,profile=profile,results=results,guard=guards,generator=generator))
finally:
    size = sum(f.stat().st_size for f in temporary.rglob('*') if f.is_file() and not f.is_symlink())
    shutil.rmtree(temporary)
    save('cleanup',dict(removed=not temporary.exists(),bytes=size))
