"""Compare public xcpt4 fixtures and their isolated Win32 C functions."""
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
def execute(path):
    print('CASE',path.name,sha(path.read_bytes()),flush=True)
    if windows:
        try:
            r = subprocess.run([str(path.resolve())], timeout=30, capture_output=True)
        except subprocess.TimeoutExpired:
            print('TIMEOUT')
            return
        print('RESULT',path.name,hex(r.returncode & 0xffffffff))
        for line in r.stdout.decode('ascii',errors='replace').splitlines():
            if re.search(r'test|observed|failed|succeeded|done|enter|suite',line,re.I):
                print(line.strip()[:120])
        print('END',path.name,flush=True)
def build(src, name, opt):
    file = out/(name+'.c')
    file.write_bytes(src.encode())
    call([clang,'--target=i686-pc-windows-msvc','-msse2','-mlong-double-80',
          '-U__LDBL_MANT_DIG__','-D__LDBL_MANT_DIG__=64','-Wno-everything','-ffreestanding',
          '-fno-stack-protector','-fms-extensions','-fasync-exceptions','-fexceptions',
          '-fwrapv','-fno-strict-aliasing','-fno-delete-null-pointer-checks','-fno-builtin',
          '-std=gnu11','-O'+str(opt),'-c',file.name,'-o',name+'.obj'])
    call([link,'/entry:mainCRTStartup','/machine:x86','/subsystem:console','/nodefaultlib',
          *aliases,'/safeseh','registration.obj',name+'.obj',*[x+'.lib' for x in exports],'/out:'+name+'.exe'])
    raw=(out/(name+'.exe')).read_bytes()
    header=struct.unpack_from('<I',raw,60)[0]
    assert not struct.unpack_from('<H',raw,header+94)[0]&0x400
    assert struct.unpack_from('<I',raw,header+24+96+80)[0]
    execute(out/(name+'.exe'))
for name in ['local0o0','local1o0','ref0o0','ref1o2']:
    build((root/(name+'.c')).read_text(), name, int(name[-1]))
for n,r in json.loads((root/'inputs.json').read_text()).items():
    if n not in ['153']:continue
    binary = Path('inputs', r['path']) if windows else Path('corpus',r['path'].split('windows-eh/')[1])
    raw = binary.read_bytes()
    assert sha(raw) == r['sha']
    execute(binary)
    src = (root/('case'+n+'.c')).read_text()
    img = bytearray(int(re.search(r'uint8_t unk_400000\[(\d+)\]=',src)[1]))
    h = lambda a:struct.unpack_from('<H',raw,a)[0]
    w = lambda a:struct.unpack_from('<I',raw,a)[0]
    pe = w(60)
    for j in range(h(pe+6)):
        t=pe+24+h(pe+20)+40*j
        a=w(t+12)
        p=w(t+20)
        z=min(w(t+16),len(img)-a)
        if z>0 and p:
            img[a:a+z]=raw[p:p+z]
    src=src.replace('\n#include "image.inc"\n',','.join(str(x) for x in img))
    assert sha(src.encode())==r['case']
    def protect(m):
        code=m[0]
        if '__except (EXCEPTION_EXECUTE_HANDLER)' not in code or '_Alignas' in code: return code
        return code.replace('L_frame_setup:', 'L_frame_setup:\n    __asm__ volatile ("" ::: "esi", "edi", "ebx");',1)
    pattern=r'^[^ \n;][^\n;]*? \w+\([^\n;]*\) \{\n.*?^\}$'
    guarded=re.sub(pattern,protect,src,flags=re.M|re.S)
    assert guarded != src
    fn=re.search(r'uint32_t sub_405390\(uint32_t arg0\) \{\n.*?^}',guarded,flags=re.M|re.S)[0]
    def case(style,alt):
        src=guarded.replace(fn,alt)
        assert src!=guarded or style=='base'
        build(src,style+n+'o2',2)
    case('base',fn)
    if windows:
        call([clang,'--target=i686-pc-windows-msvc','-msse2','-mlong-double-80','-U__LDBL_MANT_DIG__','-D__LDBL_MANT_DIG__=64','-Wno-everything','-ffreestanding','-fno-stack-protector','-fms-extensions','-fasync-exceptions','-fexceptions','-fwrapv','-fno-strict-aliasing','-fno-delete-null-pointer-checks','-fno-builtin','-std=gnu11','-O2','-S','base153o2.c','-o','base.s'])
        asm=(out/'base.s').read_text()
        print(asm[asm.index('\n_sub_405390:'):asm.index('\n_sub_405520:')],flush=True)
    helper=r'__attribute__((noinline)) static void preserve(void){__asm__ volatile ("" ::: "memory");}'+ '\n'
    case('before',helper+fn.replace('__try {','__try { preserve();'))
    case('barrier',fn.replace('__try {','__try { __asm__ volatile ("" ::: "memory");'))
    case('after',helper+fn.replace('} __except (EXCEPTION_EXECUTE_HANDLER) {','} __except (EXCEPTION_EXECUTE_HANDLER) { preserve();'))
    case('call',helper+re.sub(r'^( +)(\w+ = \*\(\(uint32_t volatile\*\))',r'\1preserve();\n\1\2',fn,flags=re.M))
    case('volatiles',fn.replace('    uint32_t ', '    volatile uint32_t ').replace('    void* ','    void* volatile '))
    case('filter',fn.replace('EXCEPTION_EXECUTE_HANDLER','(GetExceptionInformation(), 1)'))
    case('mem',fn.replace(' = *((uint32_t volatile*)',' = __asm__BAD').replace(' = __asm__BAD',' = *((uint32_t volatile*)').replace('*(uint32_t*)','*(volatile uint32_t*)'))
