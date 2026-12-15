"""Run the public MSVC ARM64 fixture and the extracted callback checks."""
import ctypes
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess as sp

ctypes.windll.kernel32.SetErrorMode(0x8003)
root = Path(__file__).resolve().parent
print('Host', os.environ.get('PROCESSOR_ARCHITECTURE'), flush=True)

def check(path):
    raw = path.read_bytes()
    pe = struct.unpack_from('<I', raw, 60)[0]
    assert raw[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<H', raw, pe+4)[0] == 0xaa64
    return hashlib.sha256(raw).hexdigest()

original = next(Path("inputs").rglob("xcpt4-msvc-aarch64-native-gs-o2.exe"))
assert check(original) == "394638325d8c4bdfc7468a8c0c8d8c38af3ea0ea2919bb9c4f8239498b42c43e"
result = sp.run([str(original.resolve())], capture_output=True, timeout=45)
rows = [s.strip() for s in result.stdout.decode('ascii', errors='replace').splitlines() if re.match(r'test[0-9]+\.', s.strip())]
print("ORIGINAL", check(original), result.returncode, len(rows), flush=True)
for row in rows:
    print(row)
assert result.returncode == 0 and not result.stderr
assert [int(row.split('.')[0][4:]) for row in rows] == list(range(1, 91))
assert all(row.endswith(('succeeded','passed','skipped')) for row in rows)
vswhere = r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe'
vs = sp.check_output([vswhere, '-latest', '-products', '*', '-requires',
                       'Microsoft.VisualStudio.Component.VC.Tools.ARM64', '-property',
                       'installationPath'], text=True).strip()
setup = Path(vs) / 'VC/Auxiliary/Build/vcvarsall.bat'
assert setup.is_file(), setup
driver = Path("check.cmd")
lines = ['@echo off', f'call "{setup}" arm64', 'if errorlevel 1 exit /b 1']
cases = []
for src in sorted(root.glob('*.c')):
    for level in ['Od', 'O2']:
        exe = Path(src.stem + '-' + level + '.exe')
        lines.append(f'cl /nologo /TC /std:c11 /{level} /W1 /Fe:{exe} "{src}"')
        lines.append('if errorlevel 1 exit /b 1')
        cases.append((src, exe))
driver.write_text('\n'.join(lines) + '\n')
sp.run(['cmd', '/c', 'check.cmd'], check=True, timeout=180)
assert len(cases) == 8
failed = []
for src, exe in cases:
    digest = hashlib.sha256(src.read_text().encode()).hexdigest()
    print('INPUT', exe, digest, check(exe), flush=True)
    test = sp.run([str(exe.resolve())], timeout=20, capture_output=True, text=True)
    print('RESULT', exe, test.returncode, test.stdout.strip(), flush=True)
    if test.returncode or 'ARM64 OK' not in test.stdout:
        failed.append(str(exe))
assert not failed, failed

# Each leaf is a complete Clang ARM64 definition, including its epilogue.
leaves=sorted((root/'leaves').glob('*.c'))
assert len(leaves)==24 and os.environ['PROCESSOR_ARCHITECTURE'].upper()=='ARM64'
driver=Path('leaves.cmd')
lines=['@echo off',f'call "{setup}" arm64','if errorlevel 1 exit /b 1',
       r'set "PATH=%ProgramFiles%\LLVM\bin;%VSINSTALLDIR%VC\Tools\Llvm\ARM64\bin;%VSINSTALLDIR%VC\Tools\Llvm\x64\bin;%PATH%"',
       'where clang-cl','clang-cl --version']
checks=[]
for src in leaves:
    for level in ['Od','O2']:
        exe=Path(src.stem+'-'+level+'.exe')
        lines.append(f'clang-cl --target=aarch64-pc-windows-msvc /TC /std:c11 /{level} /W1 /Fe:{exe} "{src}"')
        lines.append('if errorlevel 1 exit /b 1')
        checks.append((src,exe))
driver.write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','leaves.cmd'],check=True,timeout=310)
for src,exe in checks:
    res=sp.run([str(exe.resolve())],timeout=10,capture_output=True,text=True)
    print('LEAF',exe,hashlib.sha256(src.read_text().encode()).hexdigest(),check(exe),res.returncode,res.stdout.strip(),flush=True)
    assert res.returncode==0 and 'ARM64 LEAF OK' in res.stdout
print('ARM64 PASS',len(checks),'leaf builds')

# Extracted save, reload, branch, compare and report. The driver records
# the terminal call using a non-returning test double.
sources=sorted((root/'paired').glob('*.c'))
assert len(sources)==8
driver=Path('pairs.cmd')
lines=lines[:6]
checks=[]
for src in sources:
    for level in ['Od','O2']:
        exe=Path(src.stem+'-'+level+'.exe')
        lines.append(f'clang-cl --target=aarch64-pc-windows-msvc /TC /std:c11 /{level} /W1 /clang:-fno-strict-aliasing /Fe:{exe} "{src}"')
        lines.append('if errorlevel 1 exit /b 1')
        checks.append((src,exe))
driver.write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','pairs.cmd'],check=True,timeout=240)
for src,exe in checks:
    res=sp.run([str(exe.resolve())],timeout=15,capture_output=True,text=True)
    print('PAIRED',exe,hashlib.sha256(src.read_text().encode()).hexdigest(),check(exe),res.returncode,res.stdout.strip(),flush=True)
    assert res.returncode==0 and 'PAIR OK 6336 checks' in res.stdout
print('ARM64 PASS',len(checks),'paired builds')

# A child runs the unmodified terminal routine. Require the ARM64 status
# and the adjacent W0 and BRK instructions in the linked image.
for src,exe in checks:
    assert bytes.fromhex('4000805260003ed4') in exe.read_bytes()
    results=[]
    for c in 'ABCDEFGHIJKLMNOP':
        child=sp.run([str(exe.resolve()),c],timeout=12,capture_output=True)
        results.append('%08X'%(child.returncode&0xffffffff))
    print('TERMINAL',exe,','.join(results),flush=True)
    assert results==['C0000409']*16
print('ARM64 PASS',len(checks)*16,'terminal children')

# Empty-table calls with controlled imports. Check both branches and
# record the actual cleanup sequence on a first-chance exception.
sources=sorted((root/'empty').glob('*.c'))
assert len(sources)==8
lines=lines[:3]
checks=[]
for src in sources:
    for level in ['Od','O2']:
        exe=Path(src.stem+'-'+level+'.exe')
        lines.append(f'clang-cl --target=aarch64-pc-windows-msvc /TC /std:c11 /{level} /W1 /clang:-fno-strict-aliasing /Fe:{exe} "{src}"')
        lines.append('if errorlevel 1 exit /b 1')
        checks.append((src,exe))
Path('empty.cmd').write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','empty.cmd'],check=True,timeout=240)
failed=[]
for src,exe in checks:
    res=sp.run([str(exe.resolve())],timeout=15,capture_output=True,text=True)
    print('EMPTY',exe,hashlib.sha256(src.read_text().encode()).hexdigest(),check(exe),res.returncode,res.stdout.strip(),flush=True)
    if res.returncode!=0 or 'EMPTY OK 512 checks' not in res.stdout:
        failed.append(str(exe))
assert not failed, failed
print('ARM64 PASS',len(checks),'empty builds')

# Compare X0 at a bare epilogue after _local_unwind from each origin.
sources=sorted((root/'resume').glob('*.c'))
lines=lines[:3]
checks=[]
for src in sources:
    for level in ['Od','O2']:
        exe=Path('resume-'+src.stem+'-'+level+'.exe')
        lines.append(f'clang-cl --target=aarch64-pc-windows-msvc /TC /std:c11 /MD /{level} /W1 /clang:-fno-strict-aliasing /Fe:{exe} "{src}"')
        lines.append('if errorlevel 1 exit /b 1')
        checks.append((src,exe))
Path('resume.cmd').write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','resume.cmd'],check=True,timeout=240)
failed=[]
for src,exe in checks:
    res=sp.run([str(exe.resolve())],timeout=15,capture_output=True,text=True)
    print('RESUME',exe,hashlib.sha256(src.read_text().encode()).hexdigest(),check(exe),res.returncode,res.stdout.strip(),flush=True)
    if res.returncode!=0 or 'RESUME OK ' not in res.stdout:
        failed.append(str(exe))
assert not failed, failed
print('ARM64 PASS',len(checks),'resume builds')
