"""Query documented Win32 enclave and Windows Hypervisor Platform interfaces."""

import ctypes
import json
from pathlib import Path
import sys


def enclave_types():
    query = ctypes.WinDLL("kernel32", use_last_error=True).IsEnclaveTypeSupported
    query.argtypes = [ctypes.c_uint32]
    query.restype = ctypes.c_int
    result = {}
    for name, kind in (("sgx", 1), ("sgx2", 2), ("vbs", 16)):
        ctypes.set_last_error(0)
        supported = bool(query(kind))
        result[name] = {"supported": supported,
                        "winerror": None if supported else ctypes.get_last_error()}
    return result


def hypervisor():
    try:
        query = ctypes.WinDLL("WinHvPlatform").WHvGetCapability
    except OSError as error:
        if error.winerror != 126:  # ERROR_MOD_NOT_FOUND
            raise
        return {"library_available": False, "winerror": error.winerror}
    query.argtypes = [ctypes.c_uint32, ctypes.c_void_p, ctypes.c_uint32,
                      ctypes.POINTER(ctypes.c_uint32)]
    query.restype = ctypes.c_int32
    report = {"library_available": True}
    for name, code, size in (("hypervisor_present", 0, 4), ("extended_vm_exits", 2, 8),
                             ("vmx_entry_controls", 0x2004, 8),
                             ("vmx_true_entry_controls", 0x2010, 8)):
        value = ctypes.c_uint64()
        written = ctypes.c_uint32()
        status = query(code, ctypes.byref(value), ctypes.sizeof(value), ctypes.byref(written))
        row = {"hresult": hex(status & 0xffffffff), "written": written.value}
        if status == 0:
            if written.value != size:
                raise ValueError(f"{name}: expected {size} bytes, got {written.value}")
            row["value"] = hex(value.value)
            if name.startswith("vmx_"):
                row["smm_entry_allowed"] = bool((value.value >> 32) & (1 << 10))
            elif name == "extended_vm_exits":
                row["apic_smi_exit_trap"] = bool(value.value & (1 << 4))
        report[name] = row
    return report


if __name__ == "__main__":
    result = json.dumps(hypervisor(), indent=2) + "\n"
    Path(sys.argv[1]).write_text(result)
    print(result, end="")
