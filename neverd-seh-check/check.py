import sys
if sys.platform == "win32":
    import subprocess
    from pathlib import Path
    subprocess.run([sys.executable, Path(__file__).parent / "x64/verify.py"], check=True)
if sys.platform == "win32":
    PATCH="diff --git a/lib/fast/FastDecompile.cpp b/lib/fast/FastDecompile.cpp\nindex 8545e1d9d9..b2ecd25428 100644\n--- a/lib/fast/FastDecompile.cpp\n+++ b/lib/fast/FastDecompile.cpp\n@@ -231,6 +231,34 @@ template <class Fn> void eachCallerRange(size_t Count, Fn Work) {\n   });\n }\n \n+/// Give each worker its own cursor within the current batch. Keep this\n+/// loop outside the generic scheduling lambda. MSVC 19.52 crashes while\n+/// instantiating the third nested closure there.\n+template <class Fn>\n+void eachWalk(llvm::ArrayRef<size_t> Order, size_t SingleWalkCount, Fn &Work) {\n+  const size_t Count = Order.size();\n+  constexpr size_t WalkBatchSize = fast::limits::kShortWalkBatch;\n+  const size_t Short = Count - SingleWalkCount;\n+  const size_t WalkClaims =\n+      SingleWalkCount + Short / WalkBatchSize + (Short % WalkBatchSize != 0);\n+  parallelForEach(WalkClaims, [&](auto Claim, size_t Total) {\n+    size_t WalkCursor = 0, End = 0;\n+    auto Next = [&] {\n+      if (WalkCursor == End) {\n+        const size_t I = Claim();\n+        if (I >= Total)\n+          return Count;\n+        if (I < SingleWalkCount)\n+          return Order[I];\n+        WalkCursor = SingleWalkCount + (I - SingleWalkCount) * WalkBatchSize;\n+        End = std::min(WalkCursor + WalkBatchSize, Count);\n+      }\n+      return Order[WalkCursor++];\n+    };\n+    Work(Next, Count);\n+  });\n+}\n+\n /// The walks of the workers of one reading, handed from those of one pass\n /// to those of the next: a worker starts with the room the walks before it\n /// grew, instead of growing its operations again from nothing each pass. Only\n@@ -3338,26 +3366,7 @@ llvm::Error run(const BinaryImage &Image,\n       for (size_t I = 0; I < Count; ++I)\n         Order[Starts[llvm::countl_zero(Weight[I])]++] = I;\n     }\n-    constexpr size_t WalkBatchSize = fast::limits::kShortWalkBatch;\n-    const size_t Short = Count - SingleWalkCount;\n-    const size_t WalkClaims =\n-        SingleWalkCount + Short / WalkBatchSize + (Short % WalkBatchSize != 0);\n-    parallelForEach(WalkClaims, [&](auto Claim, size_t Total) {\n-      size_t WalkCursor = 0, End = 0;\n-      auto Next = [&] {\n-        if (WalkCursor == End) {\n-          const size_t I = Claim();\n-          if (I >= Total)\n-            return Count;\n-          if (I < SingleWalkCount)\n-            return Order[I];\n-          WalkCursor = SingleWalkCount + (I - SingleWalkCount) * WalkBatchSize;\n-          End = std::min(WalkCursor + WalkBatchSize, Count);\n-        }\n-        return Order[WalkCursor++];\n-      };\n-      Work(Next, Count);\n-    });\n+    eachWalk(Order, SingleWalkCount, Work);\n   };\n   // Both passes start the longest walks first. Keep one outlier's\n   // arrays for its own listing, even if a different worker claims it.\n"
    """Compile the public Windows test's scheduler on the same toolset as the CI job."""
    import subprocess as sp, hashlib, zipfile, shutil,sys,ctypes
    ctypes.windll.kernel32.SetErrorMode(0x8003)
    from pathlib import Path as P
    if sys.platform!='win32':sys.exit()
    def run(*args):
        print('EXEC',args[0],args[-1],flush=True)
        sp.run(args,check=True,timeout=180)
    run('git','init','-q','repo')
    run('git','-C','repo','-c','core.autocrlf=false','fetch','--depth=1','https://github.com/NeverSight/NeverD.git','1c0fd1e84fe1d6dfbda5f23751a192e5cfeb73b3')
    run('git','-C','repo','-c','core.autocrlf=false','checkout','FETCH_HEAD','--','include','lib/fast')
    run('git','init','-q','cs')
    run('git','-C','cs','fetch','--depth=1','https://github.com/NeverSight/capstone.git','2174969bbe1f78c10f5bf0711d889d5b47ab0240')
    run('git','-C','cs','checkout','FETCH_HEAD','--','include')
    run('curl.exe','-sSfL','--retry','2','-o','headers.zip','https://github.com/NeverSight/llvm-project/releases/download/neverd-llvm-v23.0.0-r26/neverd-llvm-windows-x64.zip')
    assert hashlib.file_digest(open('headers.zip','rb'),'sha256').hexdigest()=='979d5c11f316c730d4e76c89d5f5c54cdc3f76974f5f7bab30f7fb096a63381c'
    with zipfile.ZipFile('headers.zip')as z:z.extractall(members=[n for n in z.namelist()if '/include/' in n])
    vs = sp.check_output([r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe','-latest','-products','*','-requires','Microsoft.VisualStudio.Component.VC.Tools.x86.x64','-property','installationPath'],text=True).strip()
    setup=P(vs)/'VC/Auxiliary/Build/vcvars64.bat'
    f=P('repo/lib/fast/FastDecompile.cpp')
    assert hashlib.sha256(f.read_bytes()).hexdigest()=='05a05a33c3d7b4e7e90731c2ee29ced3b54aa1454a3a8a9022fc4569a706aa46'
    flags='/TP -DUNICODE -D_CRT_NONSTDC_NO_DEPRECATE -D_CRT_NONSTDC_NO_WARNINGS -D_CRT_SECURE_NO_DEPRECATE -D_CRT_SECURE_NO_WARNINGS -D_SCL_SECURE_NO_DEPRECATE -D_SCL_SECURE_NO_WARNINGS -D_UNICODE -D__STDC_CONSTANT_MACROS -D__STDC_FORMAT_MACROS -D__STDC_LIMIT_MACROS -Irepo/include -Ineverd-llvm-windows-x64/include -Ics/include /DWIN32 /D_WINDOWS /EHsc /O2 /Ob2 /DNDEBUG -std:c++20 -MD /utf-8 /FS -c'
    P('build.cmd').write_text(f'call "{setup}" && cl {flags} {f}\n')
    baseline=f.read_bytes()
    for which in ['separate','baseline']:
        f.write_bytes(baseline)
        if which=='separate':
            P('change.patch').write_text(PATCH,encoding='utf8',newline='\n')
            run('git','-C','repo','apply','../change.patch')
        if which=='separate':
            assert hashlib.sha256(f.read_bytes().replace(b'\r\n',b'\n')).hexdigest()=='3d036c3165e4d7e7c7e9d31204dc476ea28dbf6b7938f7f10ac1a29b38496a15'
        p=sp.run(['cmd','/c','build.cmd'],capture_output=True,text=True,errors='replace',timeout=130)
        print('COMPILER',which,p.returncode,hashlib.sha256(f.read_bytes()).hexdigest(),p.stderr[:380],p.stdout[:850],flush=True)
        if which=='separate':assert p.returncode==0 and P('FastDecompile.obj').stat().st_size

"""Compare the complete public xcpt4 test suites with generated Win32 HighC."""
from pathlib import Path
import ctypes, hashlib, json, os, re, shutil, struct, subprocess, sys
root = Path(__file__).resolve().parent
out = Path("runtime")
out.mkdir(exist_ok=True)
windows = sys.platform == 'win32'
if windows:
    ctypes.windll.kernel32.SetErrorMode(0x8003)
    os.environ['PATH'] = r'C:\Program Files\LLVM\bin;' + os.environ['PATH']
clang = 'clang' if windows else 'clang-23'
link = 'lld-link' if windows else 'lld-link-23'
sha = lambda s: hashlib.sha256(s).hexdigest()
def call(cmd):
    subprocess.run(cmd, check=True, cwd=out)
call([clang, '--version'])
if windows:
    source = Path('inputs/sources/windows-seh-tests/src/xcpt4/xcpt4cxx.cpp').resolve()
    assert source.is_file()
    vs = subprocess.check_output([r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe','-latest','-products','*','-requires','Microsoft.VisualStudio.Component.VC.Tools.x86.x64','-property','installationPath'],text=True).strip()
    setup = Path(vs)/'VC/Auxiliary/Build/vcvars32.bat'
    assert setup.is_file()
    native = Path('native')
    native.mkdir(exist_ok=True)
    (native/'cxx.cmd').write_text(f'call "{setup}" && cl /nologo /MD /EHsc /O2 /LD "{source}" /link /export:Test82 /export:Test90 /out:fixture.dll\n')
    subprocess.run(['cmd','/c','cxx.cmd'],check=True,cwd=native)
    shutil.copy2(native/'fixture.dll',out)
exports = dict(fixture='Test82 Test90',kernel32='LoadLibraryA@4 GetProcAddress@8 ExitProcess@4 RaiseException@16 IsProcessorFeaturePresent@4 SetUnhandledExceptionFilter@4 UnhandledExceptionFilter@4 GetCurrentProcess@0 TerminateProcess@8',
               ntdll='_chkstk', ucrtbase='log exp _controlfp_s _libm_sse2_exp_precise _libm_sse2_log_precise',
               msvcrt='printf fflush longjmp memset memcpy memmove memcpy_s',
               vcruntime140='_except_handler3 _setjmp3 _seh_longjmp_unwind@4 _seh_longjmp_unwind4@4 _longjmpex')
aliases = ['/alternatename:__seh_longjmp_unwind4@0=__seh_longjmp_unwind4','/alternatename:__seh_longjmp_unwind@0=__seh_longjmp_unwind']
for lib, symbols in exports.items():
    text = 'LIBRARY ' + lib + '.dll\nEXPORTS\n'
    for sym in symbols.split():
        text += sym.split('@')[0] + '\n'
        if '@' in sym:
            for name in ('_', '__imp__'):
                aliases.append('/alternatename:' + name + sym + '=' + name + sym.split('@')[0])
    (out/(lib+'.def')).write_text(text)
    call([link, '/lib', '/machine:x86', '/def:'+lib+'.def', '/out:'+lib+'.lib'])
call([clang, '--target=i686-pc-windows-msvc', '-c', str(root/'registration.s'), '-o', 'registration.obj'])
cc='clang-cl' if windows else 'clang-cl-23'
aliases=[a for a in aliases if not a.startswith('/alternatename:__imp__RaiseException@16=')]+['/alternatename:__imp__RaiseException@16=_RaiseException']
def build(k,level='Od',align=0):
    name='actual'+k+level+'a'+str(align)
    src=root/('case'+k+'.c')
    flags=['-mlong-double-80','-msse2','-ffreestanding','-fasync-exceptions','-fexceptions','-fwrapv','-fno-strict-aliasing','-fno-delete-null-pointer-checks','-fno-builtin','-std=gnu11']
    if level=="O2ni":
        level="O2"
        flags+=["-fno-inline-functions"]
    if align:flags+=['-mstack-alignment='+str(align)]
    cmd=[cc,'--target=i686-pc-windows-msvc','/nologo','/EHa','/volatile:iso','/TC','/GS-','/U__LDBL_MANT_DIG__','/D__LDBL_MANT_DIG__=64','/w','/'+level,'/c','/Fo'+name+'.obj',*['/clang:'+x for x in flags],'--',str(src)]
    call(cmd)
    call([link,'/entry:mainCRTStartup','/machine:x86','/subsystem:console','/nodefaultlib',*aliases,'/safeseh','registration.obj',name+'.obj',*[x+'.lib' for x in exports],'/out:'+name+'.exe'])
    return out/(name+'.exe')
def execute(file):
    r=subprocess.run([str(file.resolve())],timeout=9,capture_output=True)
    return r.returncode & 0xffffffff, r.stdout.replace(b'\r\n', b'\n').decode('ascii',errors='replace')
def lines(text):
    return [x.strip() for x in text.splitlines() if re.match(r'^\s*test[0-9]+[.]',x)]
def check(item):
    k,mode,align=item
    try:
        file=build(k,mode,align)
        if not windows:return True
        code,text=execute(file)
        raw=expected[k]
        actual=lines(text)
        want=lines(raw)
        bad=[(j+1,x,y) for j,(x,y) in enumerate(zip(actual,want)) if x!=y]
        same=not code and text==raw and len(actual)==90
        print('CHECK', k,mode,align,same,hex(code),len(actual),sha(text.encode()),repr(bad[:10]),repr(text[-80:] if not same else ''),flush=True)
        return same
    except Exception as e:
        print('ERROR', k,mode,align,str(e)[:130],flush=True)
        return False
if __name__=='__main__':
    import concurrent.futures as cf
    print(subprocess.check_output([cc,'--version'],text=True).splitlines()[0])
    rows=json.loads((root/'inputs.json').read_text())
    expected={}
    tasks=[]
    for k,row in rows.items():
        src=(root/('case'+k+'.c')).read_text()
        assert sha(src.encode())==row['case']
        if windows:
            binary=Path('inputs',row['path'])
            assert sha(binary.read_bytes())==row['sha']
            status,text=execute(binary)
            assert not status and len(lines(text))==90
            expected[k]=text
            print('ORIGINAL',k,row['sha'],row['case'],sha(text.encode()),repr(text[:60]),repr(text[-50:]),flush=True)
        tasks.extend((k,l,a)for l in ['Od','O1','O2','Ox','O2ni'] for a in [0,4,8,16,32])
    with cf.ThreadPoolExecutor(3)as pool:results=list(pool.map(check,tasks))
    print('VERDICT',sum(results),'/',len(tasks),flush=True)
    assert all(results)
