from pathlib import Path
import ctypes, hashlib, os, subprocess as sp
ctypes.windll.kernel32.SetErrorMode(0x8003)
p = Path('cxx-check/ehpath.c')
s = p.read_text(encoding='utf8')
print('SOURCE', hashlib.sha256(s.encode()).hexdigest(), flush=True)
print(sp.check_output(['clang-cl', '--version'], text=True).splitlines()[0], flush=True)
assert s.count('ATTR static int site_') == 24
assert s.count('__asm__ __volatile__("" ::: "memory");') == 24
def check(tool, mode, align, extra=()):
    name = tool + '-' + mode + '-' + str(align) + ('-noinline' if extra else '')
    exe = name + '.exe'
    flags = []
    if tool == 'clang-cl':
        flags = ['--target=i686-pc-windows-msvc', '/clang:-fno-strict-aliasing',
                 '/clang:-fno-delete-null-pointer-checks', '/clang:-fwrapv']
        if align:
            flags += ['/clang:-mstack-alignment=' + str(align)]
    result = sp.run([tool, *flags, '/nologo', '/EHa', '/std:c11', '/TC', '/' + mode,
                     *extra, '/Fe:' + exe, str(p)], capture_output=True, text=True)
    if result.returncode:
        print('COMPILE', name, result.returncode, (result.stdout + result.stderr)[:440], flush=True)
        return False
    trial = sp.run([str(Path(exe).resolve())], capture_output=True, text=True, timeout=25)
    print('OUTCOME', name, hex(trial.returncode & 0xffffffff), trial.stdout.splitlines()[-3:], flush=True)
    return trial.returncode == 0 and 'I386 OK 1152 checks' in trial.stdout
checks = [check('clang-cl', level, alignment) for level in ['Od','O1','O2','Ox'] for alignment in [0,4,8,16,32]]
checks += [check('clang-cl', 'O2', n, ['/clang:-fno-inline-functions']) for n in [0,4,8,16,32]]
checks += [check('cl', level, 0) for level in ['Od','O1','O2','Ox']]
print('NATIVE', sum(checks), '/', len(checks), 'runs', sum(checks) * 1152, 'checks', flush=True)
assert all(checks)
