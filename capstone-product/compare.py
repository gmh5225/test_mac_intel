import ctypes as ct
import hashlib
import json
import os
from pathlib import Path
import sys
from time import perf_counter_ns, process_time_ns

library, folder = map(Path, sys.argv[1:3])
repetitions = int(sys.argv[3]) if len(sys.argv) > 3 else 0
nd = ct.CDLL(str(library.resolve()))

def api(name, result, *params):
    call = getattr(nd, "neverd_" + name)
    call.restype, call.argtypes = result, params
    return call

pointer, text, result = ct.c_void_p, ct.c_char_p, ct.c_int
create = api("session_create", pointer)
destroy = api("session_destroy", None, pointer)
load = api("session_load", result, pointer, text)
error = api("last_error", text, pointer)
release = api("free_string", None, pointer)
discover = api("session_discover_functions", result, pointer)
functions = api("functions_json", pointer, pointer)

def scan(path):
    handle = create()
    assert handle
    try:
        assert load(handle, os.fsencode(path)) == 1, error(handle)
        cpu, wall = process_time_ns(), perf_counter_ns()
        count = discover(handle)
        elapsed = [process_time_ns() - cpu, perf_counter_ns() - wall, count]
        assert count >= 20, (path, count, error(handle))
        rows = functions(handle)
        assert rows
        try:
            data = ct.string_at(rows)
        finally:
            release(rows)
        return dict(functions=count, sha256=hashlib.sha256(data).hexdigest()), elapsed
    finally:
        destroy(handle)

records, timing = {}, {}
for filename in ("riscv64-ls", "riscv64-cp"):
    path = folder / (filename + ".elf")
    records[filename], _ = scan(path)
    if repetitions:
        total = [0, 0, 0]
        for _ in range(repetitions):
            current, elapsed = scan(path)
            assert current == records[filename]
            total = [x + y for x, y in zip(total, elapsed)]
        timing[filename] = total
print(json.dumps(dict(records=records, timing=timing), sort_keys=True))
