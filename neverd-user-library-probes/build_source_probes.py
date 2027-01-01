#!/usr/bin/env python3
"""Build MSVC static libraries from source and link mapped probes."""

import hashlib
import shutil
import subprocess
import sys
import urllib.request
import zipfile
from pathlib import Path

ARCH = sys.argv[1]
HERE = Path(__file__).resolve().parent
OUT = Path("out") / ARCH
SRC = Path("src")
OUT.mkdir(parents=True, exist_ok=True)
SRC.mkdir(exist_ok=True)
FAILED = []

SOURCES = {
    "lua-5.0.3": ("https://www.lua.org/ftp/lua-5.0.3.tar.gz",
                  "1193a61b0e08acaa6eee0eecf29709179ee49c71baebc59b682a25c3b5a45671"),
    "lua-5.4.7": ("https://www.lua.org/ftp/lua-5.4.7.tar.gz",
                  "9fbf5e28ef86c69858f6d3d34eccc32e911c1a28b4120ff3e84aaa70cfbf1e30"),
    "lua-5.4.6": ("https://www.lua.org/ftp/lua-5.4.6.tar.gz",
                  "7d5ea1b9cb6aa0b59ca3dde1c6adcb57ef83a1ba8e5432c0ecd06bf439b3ad88"),
    "curl-8.11.1": ("https://curl.se/download/curl-8.11.1.tar.xz",
                    "c7ca7db48b0909743eaef34250da02c19bc61d4f1dcedd6603f109409536ab56"),
    "curl-8.11.0": ("https://curl.se/download/curl-8.11.0.tar.xz",
                    "db59cf0d671ca6e7f5c2c5ec177084a33a79e04c97e71cf183a5cdea235054eb"),
    "protobuf-3.21.12": ("https://github.com/protocolbuffers/protobuf/releases/download/v21.12/protobuf-cpp-3.21.12.tar.gz",
                         "4eab9b524aa5913c6fffb20b2a8abf5ef7f95a80bc0701f3a6dbb4c607f73460"),
    "protobuf-3.21.11": ("https://github.com/protocolbuffers/protobuf/releases/download/v21.11/protobuf-cpp-3.21.11.tar.gz",
                         "96f0ab99b7414e44e7bf9b218bb59510d61549ca68e648f19e3622f9999bec00"),
}
CMAKE = ["cmake", "-DCMAKE_POLICY_VERSION_MINIMUM=3.5", "-DCMAKE_BUILD_TYPE=Release",
         "-G", "Ninja", "-DCMAKE_POLICY_DEFAULT_CMP0091=NEW",
         "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded",
         "-DCMAKE_C_FLAGS_RELEASE=/O2 /DNDEBUG", "-DCMAKE_CXX_FLAGS_RELEASE=/O2 /DNDEBUG"]


def run(*cmd, cwd=None):
    print("+", " ".join(map(str, cmd)), flush=True)
    subprocess.run([str(c) for c in cmd], cwd=cwd, check=True)


def fetch(url, dest):
    if not dest.exists():
        req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        with urllib.request.urlopen(req, timeout=300) as r, dest.open("wb") as f:
            shutil.copyfileobj(r, f)
    return dest


def source(name):
    url, sha = SOURCES[name]
    archive = fetch(url, SRC / url.rsplit("/", 1)[1])
    if hashlib.sha256(archive.read_bytes()).hexdigest() != sha:
        raise RuntimeError(f"hash mismatch for {url}")
    run("tar", "-xf", archive.name, cwd=SRC)
    return SRC / name


def nuget(pkg, ver):
    dest = SRC / f"{pkg}.{ver}"
    archive = fetch(f"https://www.nuget.org/api/v2/package/{pkg}/{ver}", SRC / f"{pkg}.{ver}.nupkg")
    with zipfile.ZipFile(archive) as z:
        z.extractall(dest)
    return dest


def probe(name, src, includes, libs, crt="/MT", flags=(), link=()):
    exe = OUT / f"{name}-{ARCH}-probe.exe"
    mp = OUT / f"{name}-{ARCH}-probe.map"
    run("cl", "/nologo", "/O2", "/DNDEBUG", crt, f"/Fe:{exe}", f"/Fo:{SRC}\\", *flags, HERE / src,
        *[f"/I{i}" for i in includes], "/link", f"/MAP:{mp}", *link, *libs)


def keep(lib, name):
    dest = OUT / f"{name}.lib"
    shutil.copy(lib, dest)
    return dest


def lua(version, name, keep_lib=True, opt="/O2"):
    root = source(f"lua-{version}")
    obj = SRC / f"obj-{name}"
    obj.mkdir()
    if version.startswith("5.0"):
        inc = [root / "include", root / "src"]
        files = [p for p in (root / "src").glob("*.c") if p.name != "ltests.c"]
        files += list((root / "src" / "lib").glob("*.c"))
        src = "lua50_probe.c"
    else:
        inc = [root / "src"]
        files = [p for p in (root / "src").glob("*.c") if p.name not in ("lua.c", "luac.c")]
        src = "lua_probe.c"
    run("cl", "/nologo", "/c", "/MP", opt, "/MT", "/DNDEBUG", "/D_CRT_SECURE_NO_WARNINGS",
        *[f"/I{i}" for i in inc], f"/Fo{obj}\\", *files)
    lib = (OUT if keep_lib else SRC) / f"{name}.lib"
    run("lib", "/nologo", f"/OUT:{lib}", *obj.glob("*.obj"))
    probe(name, src, inc, [lib], link=[f"/WHOLEARCHIVE:{lib}"])


def curl(version, name, keep_lib=True):
    root = source(f"curl-{version}")
    build = SRC / f"b-{name}"
    run(*CMAKE, "-S", root, "-B", build, "-DBUILD_SHARED_LIBS=OFF", "-DBUILD_STATIC_LIBS=ON",
        "-DBUILD_CURL_EXE=OFF", "-DBUILD_TESTING=OFF", "-DBUILD_LIBCURL_DOCS=OFF",
        "-DBUILD_MISC_DOCS=OFF", "-DENABLE_CURL_MANUAL=OFF", "-DCURL_USE_SCHANNEL=ON",
        "-DCURL_WINDOWS_SSPI=ON", "-DCURL_STATIC_CRT=ON", "-DCURL_USE_LIBPSL=OFF",
        "-DCURL_ZLIB=OFF", "-DCURL_BROTLI=OFF", "-DCURL_ZSTD=OFF", "-DUSE_NGHTTP2=OFF",
        "-DUSE_LIBIDN2=OFF", "-DCURL_USE_LIBSSH2=OFF")
    run("cmake", "--build", build, "--target", "libcurl_static")
    lib = next((build / "lib").glob("libcurl*.lib"))
    lib = keep(lib, name) if keep_lib else lib
    probe(name, "curl_probe.c", [root / "include"],
          [lib, "ws2_32.lib", "wldap32.lib", "crypt32.lib", "normaliz.lib", "advapi32.lib",
           "bcrypt.lib", "secur32.lib", "iphlpapi.lib"], flags=["/DCURL_STATICLIB"])


def protobuf(version, name, keep_lib=True):
    root = source(f"protobuf-{version}")
    build = SRC / f"b-{name}"
    run(*CMAKE, "-S", root, "-B", build, "-Dprotobuf_BUILD_TESTS=OFF",
        "-Dprotobuf_BUILD_PROTOC_BINARIES=OFF", "-Dprotobuf_BUILD_LIBPROTOC=OFF",
        "-Dprotobuf_BUILD_SHARED_LIBS=OFF", "-Dprotobuf_MSVC_STATIC_RUNTIME=ON",
        "-Dprotobuf_WITH_ZLIB=OFF")
    run("cmake", "--build", build, "--target", "libprotobuf")
    lib = next(build.glob("libprotobuf*.lib"))
    lib = keep(lib, name) if keep_lib else lib
    probe(name, "protobuf3_probe.cpp", [root / "src"], [lib], flags=["/EHsc", "/std:c++17"])


def heldout_openssl():
    pkg = nuget("openssl-native", "3.5.5")
    d = pkg / f"lib/win-{ARCH}/native"
    probe("heldopenssl", "openssl_probe.c", [pkg / "include"],
          [d / "libcrypto_static_v143.lib", d / "libssl_static_v143.lib",
           "crypt32.lib", "ws2_32.lib", "advapi32.lib", "user32.lib"])


def heldout_lua():
    pkg = nuget("lua", "5.4.9") / "build/native"
    d = "x64" if ARCH == "x64" else "Win32"
    probe("heldlua", "lua_probe.c", [pkg / "include"],
          [pkg / f"lib/{d}/ClangCL/Release/lua_static.lib"], crt="/MD")


def heldout_boost():
    inc = nuget("boost", "1.86.0") / "lib/native/include"
    pkg = nuget("boost_filesystem-vc143", "1.86.0")
    d = "x64" if ARCH == "x64" else "x32"
    lib = next(pkg.rglob(f"libboost_filesystem-vc143-mt-s-{d}-1_86.lib"))
    probe("heldboost", "boost_probe.cpp", [inc], [lib], flags=["/EHsc", "/DBOOST_ALL_NO_LIB"])


TASKS = [
    lambda: lua("5.0.3", "srclua50"),
    lambda: lua("5.4.7", "srclua54"),
    lambda: lua("5.4.6", "heldsrclua54", False),
    lambda: lua("5.0.3", "heldsrclua50", False, "/O1"),
    lambda: curl("8.11.1", "srccurl"),
    lambda: curl("8.11.0", "heldsrccurl", False),
    heldout_openssl, heldout_lua, heldout_boost,
]
if ARCH == "x86":
    TASKS += [lambda: protobuf("3.21.12", "srcprotobuf"),
              lambda: protobuf("3.21.11", "heldsrcprotobuf", False)]

for task in TASKS:
    try:
        task()
    except Exception as exc:  # keep the other probes
        print("FAILED:", exc, flush=True)
        FAILED.append(str(exc))
(OUT / "failed.txt").write_text("\n".join(FAILED))
sys.exit(1 if FAILED else 0)
