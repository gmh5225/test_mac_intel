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

assert os.environ['PROCESSOR_ARCHITECTURE']=='ARM64'
wanted={'gs':'1a7cec11b31f759d4630e2733ed85396dc58dbaef9451e0f6cfc2701503b4eeb','no-gs':'660a140a25f35398088b43f4614579d3834e71282f3364089ddeb491bf538684'}
for k,digest in wanted.items():
    path=next(Path("inputs").rglob('xcpt4-clang-cl-aarch64-native-'+k+'-o2.exe'))
    assert check(path)==digest
    result=sp.run([str(path.resolve())],capture_output=True,timeout=60)
    rows=[s.strip() for s in result.stdout.decode('ascii',errors='replace').splitlines() if re.match(r'test[0-9]+\.',s.strip())]
    print("ORIGINAL",k,digest,result.returncode,len(rows),flush=True)
    for s in rows:
        print('CASE',k,s,flush=True)
    print('ERR',k,result.stderr[:150],flush=True)

# The CRT may not flush its stdout pipe after a test terminates on an
# intentional exception. Repeat with a private console buffer to record
# the last test name without changing the PE or its exception handling.
import msvcrt
from ctypes import wintypes as t
api=ctypes.WinDLL("kernel32",use_last_error=True)
api.AllocConsole()
api.CreateConsoleScreenBuffer.argtypes=[t.DWORD,t.DWORD,t.LPVOID,t.DWORD,t.LPVOID]
api.CreateConsoleScreenBuffer.restype=t.HANDLE
api.ReadConsoleOutputCharacterW.argtypes=[t.HANDLE,t.LPWSTR,t.DWORD,t.DWORD,ctypes.POINTER(t.DWORD)]
api.SetConsoleScreenBufferSize.argtypes=[t.HANDLE,t.DWORD]
for k,digest in wanted.items():
    path=next(Path("inputs").rglob('xcpt4-clang-cl-aarch64-native-'+k+'-o2.exe'))
    assert check(path)==digest
    h=api.CreateConsoleScreenBuffer(0xc0000000,3,None,1,None)
    if h in (None, -1, ctypes.c_void_p(-1).value):
        raise ctypes.WinError(ctypes.get_last_error())
    width,rows=180,400
    if not api.SetConsoleScreenBufferSize(h,(rows<<16)|width):
        raise ctypes.WinError(ctypes.get_last_error())
    with os.fdopen(msvcrt.open_osfhandle(h,os.O_BINARY|os.O_WRONLY),'wb',buffering=0) as screen:
        result=sp.run([str(path.resolve())],stdout=screen,stderr=sp.PIPE,timeout=60)
        print('CONSOLE',k,digest,result.returncode,flush=True)
        for y in range(rows):
            buf=ctypes.create_unicode_buffer(width+1)
            n=t.DWORD()
            if not api.ReadConsoleOutputCharacterW(h,buf,width,y<<16,ctypes.byref(n)):
                raise ctypes.WinError(ctypes.get_last_error())
            if buf.value.strip():
                print('ROW',k,y,buf.value.strip(),flush=True)
