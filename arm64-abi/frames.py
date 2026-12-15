"""Native Windows on ARM. Exercise both recovered parent words, filters, and original pre-scope faults."""
import os,struct,subprocess as sp,hashlib
from pathlib import Path
assert os.environ['PROCESSOR_ARCHITECTURE']=='ARM64'
vswhere = r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe'
vs = sp.check_output([vswhere, '-latest', '-products', '*', '-requires',
                       'Microsoft.VisualStudio.Component.VC.Tools.ARM64', '-property',
                       'installationPath'], text=True).strip()
setup = Path(vs) / 'VC/Auxiliary/Build/vcvarsall.bat'
assert setup.is_file(), setup
ops=sorted(Path('arm64-abi').glob('*-ok.c'))
assert len(ops)==16
lines=['@echo off',f'call "{setup}" arm64','if errorlevel 1 exit /b 1',
       'set "PATH=C:\\Program Files\\LLVM\\bin;%PATH%"', 'clang-cl --version']
for f in ops:
    for level in ['Od','O2']:
        exe=f.stem+'-'+level+'.exe'
        lines+=[f'clang-cl --target=aarch64-pc-windows-msvc /TC /EHa /std:c11 /MD /{level} /W1 /clang:-fno-strict-aliasing /clang:-fno-delete-null-pointer-checks /clang:-fwrapv /Fe:{exe} "{f}" || exit /b 1']
Path('check.cmd').write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','check.cmd'],check=True)
bad=[]
for f in ops:
    for level in ['Od','O2']:
        exe=Path(f.stem+'-'+level+'.exe')
        raw=exe.read_bytes()
        assert struct.unpack_from('<H',raw,struct.unpack_from('<I',raw,60)[0]+4)[0]==0xaa64
        p=sp.run([str(exe.resolve())],capture_output=True,timeout=25,text=True)
        print('FRAME',f.name,level,hashlib.sha256(f.read_text().encode()).hexdigest(),hashlib.sha256(raw).hexdigest(),hex(p.returncode&0xffffffff),p.stdout.strip(),p.stderr.strip(),flush=True)
        if p.returncode or p.stdout.strip()!='OK 160' or p.stderr:bad.append(exe.name)
assert not bad,bad
