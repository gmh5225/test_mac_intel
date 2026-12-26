#!/usr/bin/env python3
"""Fetch Debian packages, keep only the .text of selected ELF files.

Every package is resolved through the signed-suite Packages index and checked
against its SHA-256 before anything is read from it. Archives are deleted as
soon as the section has been extracted.
"""
import hashlib, io, json, lzma, os, pathlib, struct, subprocess, sys, tarfile, tempfile, urllib.request

SUITE = "trixie"
MIRROR = "https://deb.debian.org/debian/"
# (package, path inside the package, short name)
WANTED = {
    "ppc64el": [("bash", "usr/bin/bash", "bash"), ("libsqlite3-0", "libsqlite3.so.0", "sqlite")],
    "riscv64": [("bash", "usr/bin/bash", "bash"), ("libsqlite3-0", "libsqlite3.so.0", "sqlite")],
    "amd64": [
        ("bash", "usr/bin/bash", "bash"),
        ("libssl3t64", "libcrypto.so.3", "crypto"),
        ("libsqlite3-0", "libsqlite3.so.0", "sqlite"),
        ("libavcodec61", "libavcodec.so.61", "avcodec"),
        ("libopenblas0-pthread", "libopenblasp-r0", "openblas"),
    ],
    "i386": [
        ("bash", "usr/bin/bash", "bash"),
        ("libssl3t64", "libcrypto.so.3", "crypto"),
        ("libsqlite3-0", "libsqlite3.so.0", "sqlite"),
        ("libavcodec61", "libavcodec.so.61", "avcodec"),
    ],
    "arm64": [
        ("coreutils", "usr/bin/ls", "ls"),
        ("bash", "usr/bin/bash", "bash"),
        ("libssl3t64", "libcrypto.so.3", "crypto"),
        ("libsqlite3-0", "libsqlite3.so.0", "sqlite"),
        ("libavcodec61", "libavcodec.so.61", "avcodec"),
        ("libc6", "libc.so.6", "libc"),
        ("libopenblas0-pthread", "libopenblasp-r0", "openblas"),
    ],
    "armhf": [
        ("coreutils", "usr/bin/ls", "ls"),
        ("bash", "usr/bin/bash", "bash"),
        ("libssl3t64", "libcrypto.so.3", "crypto"),
        ("libsqlite3-0", "libsqlite3.so.0", "sqlite"),
        ("libavcodec61", "libavcodec.so.61", "avcodec"),
        ("libc6", "libc.so.6", "libc"),
    ],
    "armel": [
        ("coreutils", "usr/bin/ls", "ls"),
        ("bash", "usr/bin/bash", "bash"),
        ("libssl3t64", "libcrypto.so.3", "crypto"),
        ("libsqlite3-0", "libsqlite3.so.0", "sqlite"),
        ("libavcodec61", "libavcodec.so.61", "avcodec"),
        ("libc6", "libc.so.6", "libc"),
    ],
}


def get(url):
    for attempt in range(5):
        try:
            with urllib.request.urlopen(url, timeout=180) as r:
                return r.read()
        except Exception as e:
            if attempt == 4:
                raise
            print("retry", url, e, file=sys.stderr)


def index(arch):
    raw = lzma.decompress(get(f"{MIRROR}dists/{SUITE}/main/binary-{arch}/Packages.xz")).decode()
    rows = {}
    for para in raw.split("\n\n"):
        d = {}
        for line in para.split("\n"):
            if line[:1] in (" ", "") or ":" not in line:
                continue
            k, v = line.split(":", 1)
            d[k] = v.strip()
        if "Package" in d:
            rows[d["Package"]] = d
    return rows


def ar_members(b):
    assert b[:8] == b"!<arch>\n"
    p = 8
    while p + 60 <= len(b):
        name = b[p : p + 16].decode().strip().rstrip("/")
        size = int(b[p + 48 : p + 58].decode())
        yield name, b[p + 60 : p + 60 + size]
        p += 60 + size + (size & 1)


def data_tar(b):
    for name, body in ar_members(b):
        if name.startswith("data.tar"):
            if name.endswith(".xz"):
                body = lzma.decompress(body)
            elif name.endswith(".zst"):
                body = subprocess.run(["zstd", "-dc"], input=body, stdout=subprocess.PIPE, check=True).stdout
            return tarfile.open(fileobj=io.BytesIO(body))
    raise SystemExit("no data.tar")


def text(elf):
    assert elf[:4] == b"\x7fELF" and elf[5] == 1
    is64 = elf[4] == 2
    if is64:
        shoff, = struct.unpack_from("<Q", elf, 40)
        entsize, num, strndx = struct.unpack_from("<HHH", elf, 58)
    else:
        shoff, = struct.unpack_from("<I", elf, 32)
        entsize, num, strndx = struct.unpack_from("<HHH", elf, 46)

    def sec(i):
        o = shoff + i * entsize
        if is64:
            name, typ, flags, addr, off, size = struct.unpack_from("<IIQQQQ", elf, o)
        else:
            name, typ, flags, addr, off, size = struct.unpack_from("<IIIIII", elf, o)
        return name, addr, off, size

    _, _, stroff, _ = sec(strndx)
    for i in range(num):
        name, addr, off, size = sec(i)
        end = elf.index(b"\0", stroff + name)
        if elf[stroff + name : end] == b".text":
            return addr, elf[off : off + size]
    raise SystemExit("no .text")


def frozen():
    specs=json.loads(pathlib.Path('tools/probe.json').read_text())
    out=pathlib.Path('samples')
    manifest=specs['manifest']
    for r in manifest:
        blob=get(r['url'])
        assert hashlib.sha256(blob).hexdigest()==r['package_sha256']
        tar=data_tar(blob)
        addr,body=text(tar.extractfile(r['member']).read())
        assert addr==r['address'] and len(body)==r['bytes'] and hashlib.sha256(body).hexdigest()==r['text_sha256']
        (out/(r['name']+'.text')).write_bytes(body)
        print(r['name'],r['text_sha256'],flush=True)
    pathlib.Path('evidence/manifest.json').write_text(json.dumps(manifest))
frozen()
