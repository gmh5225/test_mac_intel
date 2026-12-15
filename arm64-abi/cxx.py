"""Run the two original public ARM64 nested exception probes."""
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

assert os.environ['PROCESSOR_ARCHITECTURE']=='ARM64'
wanted={'gs':'cb6569faaed74167b2b22ab9b33a6e94b3adfd01e39ee558c0f00ed3c56855dd',
        'no-gs':'1640dff64dd6e0e3fce5b4186d395ab89d7f329d0d3aa238bf17194b85abe7c4'}
for k,digest in wanted.items():
    path,=Path("inputs").rglob('cxx_eh_probe-clang-cl-aarch64-native-'+k+'-o2.exe')
    assert check(path)==digest
    for trial in range(8):
        p=sp.run([str(path.resolve())],capture_output=True,timeout=30,text=True)
        print("NESTED",k,digest,trial,p.returncode,p.stdout.strip(),p.stderr.strip(),flush=True)
        assert p.returncode==0 and p.stdout.strip()=='C++ EH probe passed' and not p.stderr
