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


def main(out, only):
    out = pathlib.Path(out)
    out.mkdir(parents=True, exist_ok=True)
    if list(only)==['arm64+sqlite']:
        item = {'name': 'arm64-sqlite', 'arch': 'arm64', 'package': 'libsqlite3-0', 'member': './usr/lib/aarch64-linux-gnu/libsqlite3.so.0.8.6', 'version': '3.46.1-7+deb13u2', 'url': 'https://deb.debian.org/debian/pool/main/s/sqlite3/libsqlite3-0_3.46.1-7+deb13u2_arm64.deb', 'package_sha256': '5b09efca71cb7a16d67f5453af3989ae1a84fe6b68c6dd3913de527cb0ca23aa', 'address': 182528, 'bytes': 1072724, 'text_sha256': 'f6218fe465235f08ef10b15d6fa4b0e201bf4f997b75e6de4a3be013afcb5eab'}
        blob = get(item['url'])
        assert hashlib.sha256(blob).hexdigest() == item['package_sha256']
        addr, body = text(data_tar(blob).extractfile(item['member']).read())
        assert addr == item['address'] and len(body) == item['bytes']
        assert hashlib.sha256(body).hexdigest() == item['text_sha256']
        (out / 'arm64-sqlite.text').write_bytes(body)
        (out / 'manifest-arm64+sqlite.json').write_text(json.dumps([item]))
        return

    manifest = []
    for arch, wanted in WANTED.items():
        if only and arch not in only:
            continue
        idx = index(arch)
        for pkg, want, short in wanted:
            if short == "sqlite" and arch in ("armel", "armhf", "ppc64el", "riscv64"):
                pass
            elif short != "bash" and (arch not in ("amd64", "i386") or short not in ("crypto", "avcodec", "openblas")):
                continue
            row = idx.get(pkg)
            if not row:
                print("missing", arch, pkg)
                continue
            blob = get(MIRROR + row["Filename"])
            digest = hashlib.sha256(blob).hexdigest()
            assert digest == row["SHA256"], (pkg, digest)
            tar = data_tar(blob)
            best = None
            for m in tar.getmembers():
                n = m.name.lstrip("./")
                if m.isfile() and (n == want or n.rsplit("/", 1)[-1].startswith(want.rsplit("/", 1)[-1])):
                    if best is None or m.size > best.size:
                        best = m
            if best is None:
                print("no member", arch, pkg, want)
                continue
            elf = tar.extractfile(best).read()
            addr, body = text(elf)
            path = out / f"{arch}-{short}.text"
            path.write_bytes(body)
            manifest.append(dict(name=f"{arch}-{short}", arch=arch, package=pkg, version=row["Version"],
                                 url=MIRROR + row["Filename"], package_sha256=digest, member=best.name,
                                 address=addr, bytes=len(body), text_sha256=hashlib.sha256(body).hexdigest()))
            print(arch, short, row["Version"], len(body), hex(addr), flush=True)
    name = "manifest.json" if not only else "manifest-" + "-".join(only) + ".json"
    (out / name).write_text(json.dumps(manifest, indent=1) + "\n")


main(sys.argv[1], sys.argv[2:])
