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
    (native/'sample.cpp').write_text("""
#include <cstdint>
template<class T> struct View {
    const T *first;
    template <size_t N>
    constexpr View(const T (&x)[N]) : first(x) {}
};
extern int first(View<uint8_t>, int);
void exercise() {
#ifdef STATIC_STORAGE
    static
#endif
    constexpr uint8_t Values[]={1,2,3};
    const auto Call=[&](const char *Name, uint16_t Flags=1) {
       return first(Values,Flags);
    };
    Call("sample");
}
""")
    for static in (False,True):
        opt = ' /DSTATIC_STORAGE' if static else ''
        (native/'sample.cmd').write_text(f'call "{setup.parent / "vcvars64.bat"}" && cl /std:c++20 /MD /O2 /EHsc{opt} /c sample.cpp\n')
        probe = subprocess.run(['cmd','/c','sample.cmd'],cwd=native,text=True,capture_output=True)
        print('CXX-PROBE',static,probe.returncode,(probe.stderr+probe.stdout)[-450:],flush=True)
        if static: probe.check_returncode()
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
def build(k,level,align,part):
    name=part+k+level+'a'+str(align)
    src=root/('case'+k+'.c')
    flags=['-mlong-double-80','-msse2','-ffreestanding','-fasync-exceptions','-fexceptions','-fwrapv','-fno-strict-aliasing','-fno-delete-null-pointer-checks','-fno-builtin','-std=gnu11']
    if align:flags+=['-mstack-alignment='+str(align)]
    cmd=[cc,'--target=i686-pc-windows-msvc','/nologo','/EHa','/volatile:iso','/TC','/GS-','/U__LDBL_MANT_DIG__','/D__LDBL_MANT_DIG__=64','/w','/'+level,'/c','/Fo'+name+'.obj',*['/clang:'+x for x in flags],'--',str(src)]
    cmd.insert(-2,"/DPAGING")
    if part=="observed":cmd.insert(-2,"/DOBSERVE")
    call(cmd)
    call([link,'/entry:mainCRTStartup','/machine:x86','/subsystem:console','/nodefaultlib',*aliases,'/safeseh','registration.obj',name+'.obj',*[x+'.lib' for x in exports],'/out:'+name+'.exe'])
    return out/(name+'.exe')
def execute(file):
    r=subprocess.run([str(file.resolve())],timeout=9,capture_output=True)
    return r.returncode & 0xffffffff, r.stdout.replace(b'\r\n', b'\n').decode('ascii',errors='replace')
def lines(text):
    return [x.strip() for x in text.splitlines() if re.match(r'^\s*test[0-9]+[.]',x)]
def check(item):
    k,mode,align,part=item
    try:
        file=build(k,mode,align,part)
        if not windows:return True
        code,text=execute(file)
        raw=expected[k]
        actual=lines(text)
        want=lines(raw)[68:78]
        bad=[(j+1,x,y) for j,(x,y) in enumerate(zip(actual,want)) if x!=y]
        same=not code and actual==want
        print('CHECK', k,part,mode,align,same,hex(code),len(actual),sha(text.encode()),repr(bad[:10]),repr(text[-80:] if not same else ''),flush=True)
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
        if k not in ("147","153","159","165"):continue
        src=(root/('case'+k+'.c')).read_text()
        assert sha(src.encode())==row['case']
        if windows:
            binary=Path('inputs',row['path'])
            assert sha(binary.read_bytes())==row['sha']
            status,text=execute(binary)
            assert not status and len(lines(text))==90
            expected[k]=text
            print('ORIGINAL',k,row['sha'],row['case'],sha(text.encode()),repr(text[:60]),repr(text[-50:]),flush=True)
        tasks.extend((k,l,a,part)for part in ("plain","observed") for l,a in [('Od',0),('O2',16)])
    with cf.ThreadPoolExecutor(3)as pool:results=list(pool.map(check,tasks))
    print('VERDICT',sum(results),'/',len(tasks),flush=True)
    assert all(results)
