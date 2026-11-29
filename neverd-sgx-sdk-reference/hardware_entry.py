"""Run the signed divide fixture with Intel's hardware URTS and verify its ECALLs."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fixture", required=True, type=Path)
    parser.add_argument("--runtime", required=True, type=Path)
    parser.add_argument("--out", required=True, type=Path)
    args = parser.parse_args()
    fixture, runtime, out = (path.resolve() for path in (args.fixture, args.runtime, args.out))
    out.mkdir(parents=True, exist_ok=True)
    capabilities = json.loads((out / "capabilities.json").read_text())
    features = capabilities["features"]
    usable_epc = features["sgx"] and features["sgx1"] and features["first_epc_bytes"] > 0
    app = fixture / "app"
    enclave = fixture / "enclave.signed.so"
    env = dict(os.environ, LD_LIBRARY_PATH=str(runtime))
    env.pop("LD_PRELOAD", None)
    env.pop("LD_AUDIT", None)
    linked = subprocess.check_output(["ldd", app], env=env, text=True)
    (out / "ldd.txt").write_text(linked)
    if "_sim.so" in linked or "not found" in linked:
        raise ValueError("The fixture must resolve all libraries using the hardware runtime")
    libraries = {}
    for soname in ("libsgx_urts.so.2", "libsgx_enclave_common.so.1"):
        match = re.search(r"^\s*" + re.escape(soname) + r" => (\S+) ", linked, re.MULTILINE)
        if not match or Path(match[1]).resolve() != (runtime / soname).resolve():
            raise ValueError(f"{soname} must come from the pinned Intel runtime packages")
        libraries[soname] = digest(runtime / soname)

    result = subprocess.run([app, "--entry-only"], cwd=fixture, env=env, text=True,
                            capture_output=True, timeout=60)
    (out / "stdout.txt").write_text(result.stdout)
    (out / "stderr.txt").write_text(result.stderr)
    # The host validates every field before advancing to the next ECALL.
    normal = "divisor=7 status=0 result=0 handler=0 vector=0 type=0 original_pc=0 rax=0 rdx=0 r9=0000000000000000 quotient=12"
    resumed = "divisor=0 status=0 result=0 handler=1 vector=0 type=3 original_pc=1 rax=84 rdx=0 r9=1122334455667788 quotient=12"
    calls = [line for line in result.stdout.splitlines() if line.startswith("divisor=")]
    create_error = re.search(r"^sgx_create_enclave returned (0x[0-9a-f]+)$", result.stderr, re.MULTILINE)
    passed = (usable_epc and result.returncode == 0 and calls == [normal, resumed, resumed]
              and create_error is None)
    status = "passed" if passed else "failed"
    if result.returncode == 1 and create_error and not calls and int(create_error[1], 16) == 0x2006:
        status = "no-sgx-device"
    receipt = {"status": status, "source_commit": os.environ.get("GITHUB_SHA"),
               "execution_mode": "HW", "app_sha256": digest(app),
               "signed_enclave_sha256": digest(enclave), "runtime_sha256": libraries,
               "exit_code": result.returncode, "ecall_receipts": calls, "usable_epc": usable_epc,
               "sgx_create_error": create_error[1] if create_error else None}
    contents = json.dumps(receipt, indent=2) + "\n"
    (out / "hardware-entry.json").write_text(contents)
    print(contents, end="")
    if summary := os.getenv("GITHUB_STEP_SUMMARY"):
        with open(summary, "a") as stream:
            stream.write(f"Intel SGX hardware entry and resume: **{status}**. "
                         f"ECALL receipts: **{len(calls)}**.\n")
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
