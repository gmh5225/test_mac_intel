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
import json
d=Path('arm64-abi/nested')
sp.run(["git","-C","code","apply","--ignore-space-change",str((d/"bridge.patch").resolve())],check=True)
cases=json.loads((d/'cases.json').read_text())
flags='clang-cl --target=aarch64-pc-windows-msvc /nologo /MD /EHa /W0 /clang:-fno-strict-aliasing /clang:-fno-delete-null-pointer-checks /clang:-fwrapv '
c=flags+'/TC /std:c11 '
r='code/resources/c-support/neverd_eh_msvc'
lines=['@echo off',f'call "{setup}" arm64 || exit /b 1','set "PATH=C:\\Program Files\\LLVM\\bin;%PATH%"','clang-cl --version',flags+f'/O2 /c {d}/outer.cpp /Fo:outer.obj || exit /b 1',c+f'/O2 /c {r}.c /Fo:runtime.obj || exit /b 1',f'clang --target=aarch64-pc-windows-msvc -c {r}_aarch64.S -o dispatch.obj || exit /b 1']
jobs=[]
for name,row in cases.items():
 f=d/name
 n=int(name.split('-')[1])
 defs='' if n==54 else '/Dsub_140001348=sub_14000131C /Dsub_140001350=sub_140001324 /Dsub_140001368=sub_14000133C'
 helper=d/row['body']
 assert hashlib.sha256(helper.read_text(encoding='utf-8').encode()).hexdigest()==row['constructor']
 assert hashlib.sha256(f.read_text(encoding='utf-8').encode()).hexdigest()==row['sha']
 stub=Path(f.stem+'-unused.c')
 stub.write_text(''.join('void '+s+'(void){__builtin_trap();}\n' for s in row['unused']))
 for opt in ('Od','O2'):
  key=f.stem+'-'+opt
  lines+=[c+f'/{opt} /c /FI{helper} {d}/check.c {defs} /Fo:{key}-check.obj || exit /b 1']
  lines+=[c+f'/{opt} /D_CxxThrowException=observe /Fe:{key}.exe {f} {stub} {key}-check.obj outer.obj runtime.obj dispatch.obj || exit /b 1']
  jobs.append((key,row))
Path('build.cmd').write_text('\n'.join(lines)+'\n')
sp.run(['cmd','/c','build.cmd'],check=True)
bad=[]
for key,row in jobs:
 exe=Path(key+'.exe');raw=exe.read_bytes()
 assert struct.unpack_from('<H',raw,struct.unpack_from('<I',raw,60)[0]+4)[0]==0xaa64
 x=sp.run([str(exe.resolve())],capture_output=True,timeout=15)
 print('DISPATCH',key,row['sha'],hex(x.returncode),x.stdout.decode(errors='replace').strip(),flush=True)
 if x.returncode or b'NESTED 48 OK' not in x.stdout:bad.append(key)
assert not bad,bad
