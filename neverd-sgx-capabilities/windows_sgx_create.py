"""Try the documented Win32 SGX creation path in the current x64 process."""

import ctypes
from ctypes import wintypes
import json
from pathlib import Path
import struct
import sys


def main(directory):
    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel.GetCurrentProcess.argtypes = []
    kernel.GetCurrentProcess.restype = wintypes.HANDLE
    create = kernel.CreateEnclave
    create.argtypes = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_size_t, ctypes.c_size_t,
                       wintypes.DWORD, ctypes.c_void_p, wintypes.DWORD, ctypes.POINTER(wintypes.DWORD)]
    create.restype = ctypes.c_void_p
    release = kernel.VirtualFree
    release.argtypes = [ctypes.c_void_p, ctypes.c_size_t, wintypes.DWORD]
    release.restype = wintypes.BOOL
    size = 2 * 1024 * 1024
    page = 4096
    caps = json.loads((directory / "capabilities.json").read_text())
    rows = {}
    for name, kind in (("sgx", 1), ("sgx2", 2)):
        backing = ctypes.create_string_buffer(2 * page - 1)
        offset = -ctypes.addressof(backing) % page
        # SECS with one SSA frame page, MODE64BIT | DEBUG and legacy x87/SSE.
        # A null preferred address lets Windows select the aligned enclave base.
        struct.pack_into("<QQII24xQQ", backing, offset, size, 0, 1, 0, 6, 3)
        ctypes.set_last_error(0)
        base = create(kernel.GetCurrentProcess(), None, size, size, kind,
                      ctypes.byref(backing, offset), page, None)
        error = None if base else ctypes.get_last_error()
        row = {"type_supported": caps["windows_enclave_types"][name]["supported"],
               "created": bool(base), "winerror": error}
        if base:
            # MEM_RELEASE is supported for uninitialized SGX enclaves.
            row["released"] = bool(release(base, 0, 0x8000))
            if not row["released"]:
                row["release_winerror"] = ctypes.get_last_error()
        rows[name] = row
    receipt = {"source_commit": caps["source_commit"], "enclave_size": size,
               "secs_bytes": page, "types": rows}
    text = json.dumps(receipt, indent=2) + "\n"
    (directory / "windows-sgx-create.json").write_text(text)
    print(text, end="")
    # ERROR_NOT_SUPPORTED is the documented refusal. Parameter, cleanup and
    # other runtime errors remain visible as probe failures.
    return 0 if all((r["created"] and r["type_supported"] and r["released"]) or
                    (not r["type_supported"] and r["winerror"] == 50)
                    for r in rows.values()) else 1


if __name__ == "__main__":
    raise SystemExit(main(Path(sys.argv[1])))
