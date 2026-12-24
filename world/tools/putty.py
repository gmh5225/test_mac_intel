import struct, hashlib, subprocess, pathlib

base = pathlib.Path("samples")
inputs = {
    "putty-amd64": {
        "url": "https://the.earth.li/~sgtatham/putty/0.85/w64/putty.exe",
        "binary": "d01fdb5aae8f112526040a39b0bfb9e27d813003178645e65f8d1cfdb2a26c87",
    },
    "putty-pe32": {
        "url": "https://the.earth.li/~sgtatham/putty/0.85/w32/putty.exe",
        "binary": "4c70267ca03a00ea761ec358498b990a7221decb36eace9b7dbe6a751be0fb3b",
    },
}
for name in ["putty-amd64", "putty-pe32"]:
    record = inputs[name]
    data = subprocess.check_output(
        ["curl", "-fsSL", "--retry", "2", "--max-time", "45", record["url"]]
    )
    assert hashlib.sha256(data).hexdigest() == record["binary"]
    off = struct.unpack_from("<I", data, 60)[0]
    assert data[off : off + 4] == b"PE\x00\x00"
    n = struct.unpack_from("<H", data, off + 6)[0]
    start = off + 24 + struct.unpack_from("<H", data, off + 20)[0]
    for i in range(n):
        section, vsize, rva, rawsize, pos = struct.unpack_from(
            "<8sIIII", data, start + 40 * i
        )
        if section.rstrip(b"\0") == b".text":
            text = data[pos : pos + min(vsize, rawsize)]
            print(name, len(text), hashlib.sha256(text).hexdigest(), flush=True)
            (base / (name + ".text")).write_bytes(text)
            break
    else:
        raise RuntimeError(name)
