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
exports = dict(kernel32='LoadLibraryA@4 GetProcAddress@8 ExitProcess@4 RaiseException@16',
               ntdll='_chkstk', ucrtbase='_libm_sse2_exp_precise _libm_sse2_log_precise',
               msvcrt='log exp printf fflush _controlfp_s longjmp memset memcpy memmove memcpy_s',
               vcruntime140='_except_handler3 _setjmp3 _seh_longjmp_unwind@4 _longjmpex')
aliases = ['/alternatename:__seh_longjmp_unwind@0=__seh_longjmp_unwind']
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
            if re.search(r'test|failed|succeeded|done|enter|suite|observed',line,re.I):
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
    if n not in ['159','165','333']:
        continue
    for o in (0,2):
        build((root/('count'+n+'.c')).read_text(),'count'+n+'o'+str(o),o)
        def counted(match):
            return 'printf("observed %u\\n", (unsigned)(' +match[1]+'));fflush(0);\n    '+match[0]
        trace=re.sub(r'if \(\(\(unsigned\)([.\w]+) == (?:5|7|8)\)\)',counted,src)
        build(trace,'trace'+n+'o'+str(o),o)
        captured=re.sub(r'(_setjmp3\(\(int32_t \*\).*?), 2, \(uint32_t\)\(void\*\)_seh_longjmp_unwind, (?:-1|ld[0-9]+|0x\w+)\);',r'\1, 0);',src)
        assert captured!=src
        build(captured,'current'+n+'o'+str(o),o)
        framed=src.replace('} frame0;', '} frame0;').replace('uint32_t sub_4011B0(uint32_t arg0, uint32_t arg1) {','__attribute__((noinline,optnone)) uint32_t sub_4011B0(uint32_t arg0, uint32_t arg1) {')
        optless=framed.replace('uint32_t sub_401580() {','__attribute__((noinline,optnone)) uint32_t sub_401580() {').replace('uint32_t sub_4014B0() {','__attribute__((noinline,optnone)) uint32_t sub_4014B0() {').replace('uint32_t sub_4014C0() {','__attribute__((noinline,optnone)) uint32_t sub_4014C0() {')
        if o:build(optless,'declared'+n+'o'+str(o),o)
