import ctypes,hashlib,os,shlex,subprocess as sp
from pathlib import Path
def check(cmds):
    files=[c for c in cmds if Path(c['file']).name=='X86MemoryFallback32.c']
    flag='X86_I386_ESCAPED_GPR_OUTPUT'
    marked=[Path(c['file']).name for c in cmds if flag in c['command']]
    if not files:
        assert not marked;return dict(present=False,enabled=False,admission=False,sha=None)
    assert len(files)==1 and marked in ([],['X86MemoryFallback32.c'])
    c=files[0]
    if os.name=='nt':
        from ctypes import wintypes
        parser=ctypes.windll.shell32.CommandLineToArgvW;parser.argtypes=(wintypes.LPCWSTR,ctypes.POINTER(ctypes.c_int));parser.restype=ctypes.POINTER(wintypes.LPWSTR)
        count=ctypes.c_int();ptr=parser(c['command'],ctypes.byref(count));assert ptr
        try:args=[ptr[n] for n in range(count.value)]
        finally:
            free=ctypes.windll.kernel32.LocalFree;free.argtypes=[ctypes.c_void_p];free.restype=ctypes.c_void_p;free(ptr)
        args=[a for a in args if a.lower() not in ('/c','-c') and not a.lower().startswith(('/fo','-fo','/fd','-fd'))];args+=['/nologo','/EP']
    else:
        parts=iter(shlex.split(c['command']));args=[]
        for a in parts:
            if a in ('-o','-MF','-MT','-MQ'):next(parts)
            elif a not in ('-c','-MD','-MMD'):args.append(a)
        args+=['-E','-P']
    q=sp.run(args,cwd=c['directory'],capture_output=True);assert q.returncode==0,(args,q.stderr[-900:])
    source=b'\n'.join(l.rstrip() for l in q.stdout.splitlines() if l.strip())
    assert source
    return dict(present=True,enabled=bool(marked),admission=b'static bool writeEscapedGpr32' in source,sha=hashlib.sha256(source).hexdigest())
