PATCH="--- a/lib/fast/FastDecompile.cpp\n+++ b/lib/fast/FastDecompile.cpp\n@@ -230,6 +230,34 @@\n   });\n }\n \n+/// Give each worker its own cursor within the current batch. Keep this\n+/// loop outside the generic scheduling lambda. MSVC 19.52 crashes while\n+/// instantiating the third nested closure there.\n+template <class Fn>\n+void eachWalk(llvm::ArrayRef<size_t> Order, size_t SingleWalkCount, Fn &Work) {\n+  const size_t Count = Order.size();\n+  constexpr size_t WalkBatchSize = fast::limits::kShortWalkBatch;\n+  const size_t Short = Count - SingleWalkCount;\n+  const size_t WalkClaims =\n+      SingleWalkCount + Short / WalkBatchSize + (Short % WalkBatchSize != 0);\n+  parallelForEach(WalkClaims, [&](auto Claim, size_t Total) {\n+    size_t WalkCursor = 0, End = 0;\n+    auto Next = [&] {\n+      if (WalkCursor == End) {\n+        const size_t I = Claim();\n+        if (I >= Total)\n+          return Count;\n+        if (I < SingleWalkCount)\n+          return Order[I];\n+        WalkCursor = SingleWalkCount + (I - SingleWalkCount) * WalkBatchSize;\n+        End = std::min(WalkCursor + WalkBatchSize, Count);\n+      }\n+      return Order[WalkCursor++];\n+    };\n+    Work(Next, Count);\n+  });\n+}\n+\n /// The walks of the workers of one reading, handed from those of one pass\n /// to those of the next: a worker starts with the room the walks before it\n /// grew, instead of growing its operations again from nothing each pass. Only\n@@ -3290,26 +3318,7 @@\n       for (size_t I = 0; I < Count; ++I)\n         Order[Starts[llvm::countl_zero(Weight[I])]++] = I;\n     }\n-    constexpr size_t WalkBatchSize = fast::limits::kShortWalkBatch;\n-    const size_t Short = Count - SingleWalkCount;\n-    const size_t WalkClaims =\n-        SingleWalkCount + Short / WalkBatchSize + (Short % WalkBatchSize != 0);\n-    parallelForEach(WalkClaims, [&](auto Claim, size_t Total) {\n-      size_t WalkCursor = 0, End = 0;\n-      auto Next = [&] {\n-        if (WalkCursor == End) {\n-          const size_t I = Claim();\n-          if (I >= Total)\n-            return Count;\n-          if (I < SingleWalkCount)\n-            return Order[I];\n-          WalkCursor = SingleWalkCount + (I - SingleWalkCount) * WalkBatchSize;\n-          End = std::min(WalkCursor + WalkBatchSize, Count);\n-        }\n-        return Order[WalkCursor++];\n-      };\n-      Work(Next, Count);\n-    });\n+    eachWalk(Order, SingleWalkCount, Work);\n   };\n   // Both passes start the longest walks first. Keep one outlier's\n   // arrays for its own listing, even if a different worker claims it.\n"
"""Compile the public Windows test's scheduler on the same toolset as the CI job."""
import subprocess as sp, hashlib, zipfile, shutil,sys,ctypes
ctypes.windll.kernel32.SetErrorMode(0x8003)
from pathlib import Path as P
if sys.platform!='win32':sys.exit()
def run(*args):
    print('EXEC',args[0],args[-1],flush=True)
    sp.run(args,check=True,timeout=180)
run('git','init','-q','repo')
run('git','-C','repo','-c','core.autocrlf=false','fetch','--depth=1','https://github.com/NeverSight/NeverD.git','a6b59b3e6c60323dcb3cee553f7047a4b085dff8')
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
assert hashlib.sha256(f.read_bytes()).hexdigest()=='e355d79ee6724241a7c0855a4a471e1e7e1b5bb0b104a0e890cab4acf95b9d51'
flags='/TP -DUNICODE -D_CRT_NONSTDC_NO_DEPRECATE -D_CRT_NONSTDC_NO_WARNINGS -D_CRT_SECURE_NO_DEPRECATE -D_CRT_SECURE_NO_WARNINGS -D_SCL_SECURE_NO_DEPRECATE -D_SCL_SECURE_NO_WARNINGS -D_UNICODE -D__STDC_CONSTANT_MACROS -D__STDC_FORMAT_MACROS -D__STDC_LIMIT_MACROS -Irepo/include -Ineverd-llvm-windows-x64/include -Ics/include /DWIN32 /D_WINDOWS /EHsc /O2 /Ob2 /DNDEBUG -std:c++20 -MD /utf-8 /FS -c'
P('build.cmd').write_text(f'call "{setup}" && cl {flags} {f}\n')
baseline=f.read_bytes()
for which in ['separate','baseline']:
    f.write_bytes(baseline)
    if which=='separate':
        P('change.patch').write_text(PATCH,encoding='utf8',newline='\n')
        run('git','-C','repo','apply','../change.patch')
    p=sp.run(['cmd','/c','build.cmd'],capture_output=True,text=True,errors='replace',timeout=130)
    print('COMPILER',which,p.returncode,hashlib.sha256(f.read_bytes()).hexdigest(),p.stderr[:380],p.stdout[:850],flush=True)
    if which=='separate':assert p.returncode==0 and P('FastDecompile.obj').stat().st_size
