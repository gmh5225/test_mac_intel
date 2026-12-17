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
load = api("session_load", i, p, b)
entry_addr = api("session_entry_addr", u, p)
release = api("free_string", None, p)
disassemble = api("disasm_json_ex", p, p, u, i, c.c_uint)


def read(session, address, extent, flags):
    ptr = disassemble(session, address, extent, flags)
    assert ptr, error(session)
    try:
        return c.string_at(ptr)
    finally:
        release(ptr)


packed = ('10', '11', '14', '15', '28', '29', '54', '55', '56', '57', '58', '59', '5c', '5d', '5e', '5f', 'c6')
records, timings = {}, {}
for name, sample in json.loads((folder / "samples.json").read_bytes()).items():
    session = make()
    assert session
    try:
        assert load(session, os.fsencode(folder / (name + sample["extension"]))) == 1, error(session)
        entry = entry_addr(session)
        if "starts" in sample:
            spans = [(address, 160) for address in sample["starts"]]
        else:
            assert entry != 0
            spans = [(entry, 160)]
        short = list(sample.get("short_starts", ()))
        if sample.get("check_entry"):
            assert entry != 0
            short.append(entry)
        record = {"entry": entry}
        for flags in (0, 1, 4):
            result = {}
            for address, extent in [*spans, *((address, 160) for address in short)]:
                data = read(session, address, extent, flags)
                rows = json.loads(data)
                assert 1 <= len(rows) <= extent, (name, hex(address), flags, len(rows))
                assert any(row.get("mnemonic") for row in rows)
                assert int(rows[0]["addr"], 0) == address, (name, hex(address), rows[0])
                assert all(len(row["bytes"]) == row["size"] * 2 for row in rows)
                result[str(address)] = dict(rows=len(rows), sha256=hashlib.sha256(data).hexdigest(),
                    packed=sum(row["bytes"][:2].lower()=="0f" and row["bytes"][2:4].lower() in packed for row in rows),
                    legacy=sum(row["bytes"].lower().startswith("660f") for row in rows),
                    evex=sum(row["bytes"].startswith("62") for row in rows))
            assert sum(result[str(address)]["rows"] for address, _ in spans) >= 20
            if name == "libmvec-amd64":
                assert any(result[str(address)]["evex"] for address, _ in spans), result
            record[str(flags)] = result
            if not repeats:
                continue
            cpu_start, wall_start = process_time_ns(), perf_counter_ns()
            size = sum(len(read(session, address, extent, flags))
                       for _ in range(repeats) for address, extent in spans)
            wall, cpu = perf_counter_ns() - wall_start, process_time_ns() - cpu_start
            assert size > 0
            timings[f"{name}/{flags}"] = [cpu, wall, size]
        records[name] = record
    finally:
        destroy(session)
print(json.dumps(dict(records=records, timing=timings), sort_keys=True))
