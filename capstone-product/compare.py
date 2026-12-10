from collections import Counter
import ctypes as c
import hashlib
import json
import os
from pathlib import Path
import sys
from time import perf_counter_ns, process_time_ns

lib, folder = map(Path, sys.argv[1:3])
repeats = int(sys.argv[3]) if len(sys.argv) > 3 else 0
nd = c.CDLL(str(lib.resolve()))
p = c.c_void_p
b = c.c_char_p
u = c.c_uint64
i = c.c_int

def api(name, returns, *args):
    f = getattr(nd, "neverd_" + name)
    f.restype, f.argtypes = returns, args
    return f

make = api("session_create", p)
destroy = api("session_destroy", None, p)
error = api("last_error", b, p)
opts = api("session_set_load_options", i, p, b)
load = api("session_load", i, p, b)
release = api("free_string", None, p)
raw = api("disasm_json_ex", p, p, u, i, c.c_uint)
symbol = api("disasm_text", p, p, b, i)
add_enum = api("local_types_declare", p, p, b, b)
operand = api("operand_format_set", i, p, u, c.c_uint, b)
image_base = 0x10000

def receive(ptr):
    assert ptr
    data = c.string_at(ptr)
    release(ptr)
    return data

def new(path, arch):
    session = make()
    assert session
    data = json.dumps(dict(loader="binary", processor=arch, base=image_base)).encode()
    assert opts(session, data) == 0
    assert load(session, os.fsencode(path)) == 1, error(session)
    return session

cases = json.loads((folder / "samples.json").read_bytes())
result = {}
timing = {}
for name, arch, ranges in cases:
    session = new(folder / (name + ".bin"), arch)
    try:
        if name == "single":
            q = receive(add_enum(session, b"enum E { FIVE=5 };", None))
            assert not json.loads(q)["problems"]
            assert operand(session, image_base, 1, b'{"base":"enum","type":"E"}') == 0, error(session)
            data = receive(raw(session, image_base, 2, 4))
            assert json.loads(data)[0]["display_op_str"] == "eax, FIVE", data
            rec = dict(json=hashlib.sha256(data).hexdigest())
            for annotated in (0, 1):
                text = receive(symbol(session, b"0x10000", annotated))
                assert b"eax, FIVE" in text, text
                rec[str(annotated)] = hashlib.sha256(text).hexdigest()
            result[name] = rec
            continue
        checks = Counter()
        out = {}
        rows = []
        for flags in (0, 4):
            used = []
            for off, extent in ranges:
                ptr = raw(session, image_base + off, extent, flags)
                assert ptr, error(session)
                data = receive(ptr)
                records = json.loads(data)
                if records:
                    used.append((off, extent))
                    checks[flags] += len(records)
                    out[f"{flags}/{off}"] = hashlib.sha256(data).hexdigest()
            assert used and checks[flags] > 45, (name, flags, checks)
            rows.append((flags, used))
        result[name] = dict(checks=dict(checks), sha=out)
        if repeats:
            for flags, used in rows:
                ranges = [(image_base + offset, extent) for offset, extent in used]
                cpu_start, wall_start = process_time_ns(), perf_counter_ns()
                length = 0
                for _ in range(repeats):
                    for start, extent in ranges:
                        data = receive(raw(session, start, extent, flags))
                        length += len(data)
                wall, cpu = perf_counter_ns() - wall_start, process_time_ns() - cpu_start
                assert length > 0
                timing[f"{name}/{flags}"] = [cpu, wall, length]

    finally:
        destroy(session)
print(json.dumps(dict(records=result, timing=timing), sort_keys=True))
