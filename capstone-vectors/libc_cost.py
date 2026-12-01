"""Bind sampled glibc addresses to the installed library's exact debug build ID."""
from pathlib import Path
import hashlib, os, re, subprocess, urllib.request

def checked(*args, **kwargs):
    return subprocess.check_output(args, text=True, **kwargs).strip()

def build_id(path):
    notes=checked('readelf','-nW',path)
    matches=re.findall(r'Build ID: ([0-9a-f]+)',notes)
    if len(set(matches))!=1:raise ValueError((path,matches))
    return matches[0]

def configure(work,save):
    # ldd is used only on this job's own native benchmark.
    libc=Path(re.search(r'libc\.so\.6 => (\S+)',checked('ldd',work/'runner')).group(1)).resolve()
    ident=build_id(libc)
    rel=Path('usr/lib/debug/.build-id')/ident[:2]/(ident[2:]+'.debug')
    debug=Path('/')/rel
    source='runner'
    if not debug.is_file():
        packages=work/'glibc-symbols';packages.mkdir()
        version=checked('dpkg-query','-W','-f=${Version}','libc6')
        package=subprocess.run(['apt-get','download','libc6-dbg='+version],cwd=packages)
        if package.returncode==0:
            file,=packages.glob('*.deb')
            subprocess.run(['dpkg-deb','-x',file,packages],check=True)
            debug=packages/rel;source='matching distro package'
            file.unlink()
        if not debug.is_file():
            debug=packages/'libc.debug';source='Ubuntu debuginfod by build ID'
            with urllib.request.urlopen('https://debuginfod.ubuntu.com/buildid/'+ident+'/debuginfo',timeout=120)as remote,debug.open('wb') as dest:
                import shutil
                shutil.copyfileobj(remote,dest)
    assert build_id(debug)==ident
    os.environ['BENCH_LIBC_SYMBOLS']=str(debug)
    save('libc-build',dict(build_id=ident,source=source,library_sha256=hashlib.sha256(libc.read_bytes()).hexdigest(),symbols_sha256=hashlib.sha256(debug.read_bytes()).hexdigest()))

def operation(name):
    name=name.lower()
    if 'memset' in name or 'bzero' in name:return 'memset'
    if 'memcpy' in name or 'memmove' in name:return 'memcpy/memmove'
    if 'strlen' in name or 'strnlen' in name:return 'strlen/strnlen'
    if name.startswith('<libc.so.6+'):return 'unresolved libc'
    return 'other'
