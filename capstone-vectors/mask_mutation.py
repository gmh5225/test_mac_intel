import hashlib
import re
import subprocess
import sys


def change_and_check(base, build, library, executable, original_hash, run):
    sys.path.insert(0, str(base / "suite/synctools"))
    import x86_operand_specializations as owner

    public = owner.public_instruction_values()["X86_INS_KANDW"]
    path = base / "arch/X86/X86GenVexPlainDetail.inc"
    source = path.read_text()
    words = list(re.finditer(r"0x([0-9a-f]{2})\b", source))
    match = words[public // 8]
    byte = int(match[1], 16)
    mask = 1 << (public % 8)
    assert not byte & mask
    modified = source[:match.start()] + f"0x{byte | mask:02x}" + source[match.end():]
    try:
        path.write_text(modified)
        run("cmake", "--build", build, "--target", "capstone_static", "--parallel", "4")
        run("clang", "-O2", "-I", base / "include", base / "tests/unit/x86_kmask_width.c",
            library, "-lm", "-o", executable)
        fault = subprocess.run([executable], capture_output=True, text=True)
        assert fault.returncode == 1 and "mask operand width follows suffix" in fault.stderr.lower(), (fault.returncode, fault.stderr)
    finally:
        path.write_text(source)
        run("cmake", "--build", build, "--target", "capstone_static", "--parallel", "4")
    restored = hashlib.sha256(library.read_bytes()).hexdigest()
    assert restored == original_hash
    return dict(detected=True, public=public, restored_archive=restored, diagnostic=fault.stderr.strip())
