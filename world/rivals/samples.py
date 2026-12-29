import hashlib, io, json, lzma, os, pathlib, struct, subprocess, sys, tarfile, tempfile, urllib.request

def get(url):
    for attempt in range(5):
        try:
            return subprocess.check_output(["curl", "-fsSL", "--retry", "2", "--max-time", "180", url])
        except Exception as e:
            if attempt == 4:
                raise
            print("retry", url, e, file=sys.stderr)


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




manifest = [
    {
        "name": "amd64-bash",
        "arch": "amd64",
        "package": "bash",
        "version": "5.2.37-2+b10",
        "url": "https://deb.debian.org/debian/pool/main/b/bash/bash_5.2.37-2+b10_amd64.deb",
        "package_sha256": "2fd7b04f1b7caa29c4e683f5216e6af354a41e3cdcf6e75394d7cda680f9ab82",
        "member": "./usr/bin/bash",
        "address": 196160,
        "bytes": 819477,
        "text_sha256": "27d988f69471c82927950a9d0843a776043e28f67f87513894dd31b8ebb327d0"
    },
    {
        "name": "amd64-crypto",
        "arch": "amd64",
        "package": "libssl3t64",
        "version": "3.5.9-1~deb13u1",
        "url": "https://deb.debian.org/debian/pool/main/o/openssl/libssl3t64_3.5.9-1~deb13u1_amd64.deb",
        "package_sha256": "ffefb9af363e0e4592251b2533eb06453c8e470f7772e40263c4b2129251a6d5",
        "member": "./usr/lib/x86_64-linux-gnu/libcrypto.so.3",
        "address": 1064896,
        "bytes": 3636446,
        "text_sha256": "72487f4808cdad7824de40456d770f58429b91087aa8a06a4ea09f672b5eea8b"
    },
    {
        "name": "amd64-avcodec",
        "arch": "amd64",
        "package": "libavcodec61",
        "version": "7:7.1.5-0+deb13u1",
        "url": "https://deb.debian.org/debian/pool/main/f/ffmpeg/libavcodec61_7.1.5-0+deb13u1_amd64.deb",
        "package_sha256": "6c07da16b276827973463bdd22607721df1c2877641c753d2418cf6bf49a0f2e",
        "member": "./usr/lib/x86_64-linux-gnu/libavcodec.so.61.19.101",
        "address": 553280,
        "bytes": 12324078,
        "text_sha256": "01f6a9e5973c10722a0b12469d1fa64da67a8b1d3781f425b3baee94f8b20221"
    },
    {
        "name": "amd64-openblas",
        "arch": "amd64",
        "package": "libopenblas0-pthread",
        "version": "0.3.29+ds-3",
        "url": "https://deb.debian.org/debian/pool/main/o/openblas/libopenblas0-pthread_0.3.29+ds-3_amd64.deb",
        "package_sha256": "e3541ee2c956c64383054ba116fb6ef86bbaf40035d64e1795185029fdcf0807",
        "member": "./usr/lib/x86_64-linux-gnu/openblas-pthread/libopenblasp-r0.3.29.so",
        "address": 1310720,
        "bytes": 36309564,
        "text_sha256": "9e6b25bd57a78df2d6cf9054691fec3305dc672d385baa6d4e66850572da69ab"
    },
    {
        "name": "i386-bash",
        "arch": "i386",
        "package": "bash",
        "version": "5.2.37-2+b10",
        "url": "https://deb.debian.org/debian/pool/main/b/bash/bash_5.2.37-2+b10_i386.deb",
        "package_sha256": "dace549467371d92a8ee00d682a305d93d3c0918b87505718333b4056cd82641",
        "member": "./usr/bin/bash",
        "address": 134720,
        "bytes": 875300,
        "text_sha256": "24de124e269865cd4a41cc17635d28fa297f4aa374ebf1b0385ff30103e7879d"
    },
    {
        "name": "i386-crypto",
        "arch": "i386",
        "package": "libssl3t64",
        "version": "3.5.9-1~deb13u1",
        "url": "https://deb.debian.org/debian/pool/main/o/openssl/libssl3t64_3.5.9-1~deb13u1_i386.deb",
        "package_sha256": "ef61d844704251f1cc0e102999e38ee6f9d72844fca168b8e3f7627d3bbd3ac7",
        "member": "./usr/lib/i386-linux-gnu/libcrypto.so.3",
        "address": 561152,
        "bytes": 2823732,
        "text_sha256": "f5b92b7ce0365887e666b5c3ac5ddac42debcece34c43b2e5c00c602965f003f"
    },
    {
        "name": "i386-avcodec",
        "arch": "i386",
        "package": "libavcodec61",
        "version": "7:7.1.5-0+deb13u1",
        "url": "https://deb.debian.org/debian/pool/main/f/ffmpeg/libavcodec61_7.1.5-0+deb13u1_i386.deb",
        "package_sha256": "a97094393e35efc3d3d6709a96a59e36de4cb75d018f2b28df4cb8fb157ba661",
        "member": "./usr/lib/i386-linux-gnu/libavcodec.so.61.19.101",
        "address": 348096,
        "bytes": 11900820,
        "text_sha256": "8a2846ee48d719d67c9799d30e269e3221b09b5198a0ab2e2cff3087549a6131"
    }
]
known = {
    "scalar32": "4695da0079911baa99ba95efbf2b53bf2aeb82a1074ba84ee0d73267c44ff9f3",
    "scalar64": "4059a663a92deab7f25d98a613f983914ebbd9ed3116670d259d0641851343a4",
    "simd64-synthetic": "77ee83b3689d2324a983245384364f70ee6fd527c6d6791266a87c6f8a520f89",
    "putty-amd64": "c000443a8b8924ed28e75eec48a68f7a77dbb09b41244c60313d4c84237d32ab",
    "putty-pe32": "f9269b449a06aac5daf0082b2fd07fbb6bfad5d99a6864b6a584e3b71c010953"
}

base = pathlib.Path("samples")
for item in manifest:
    raw = get(item["url"])
    assert hashlib.sha256(raw).hexdigest() == item["package_sha256"]
    addr, body = text(data_tar(raw).extractfile(item["member"]).read())
    assert len(body) == item["bytes"] and addr == item["address"]
    known[item["name"]] = item["text_sha256"]
    (base / (item["name"] + ".text")).write_bytes(body)

cases = []
for name in ("putty-pe32", "putty-amd64", *sorted(x["name"] for x in manifest),
             "simd64-synthetic", "scalar16", "scalar32", "scalar64"):
    path = base / (name + ".text")
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    if name != "scalar16":
        assert digest == known[name], (name, digest, known[name])
    bits = 16 if name == "scalar16" else 32 if name.startswith("i386-") or name in ("putty-pe32", "scalar32") else 64
    cases.append({"name": name, "bits": bits, "path": "../" + str(path)})
    print(name, bits, digest)

pathlib.Path("evidence/corpus.json").write_text(json.dumps(cases, indent=2))
