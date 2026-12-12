"""Extract the runtime from one pinned Android SDK emulator image, without mounting it."""

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from zipfile import ZipFile

from pinned import digest

URL = "https://dl.google.com/android/repository/sys-img/android/arm64-v8a-33_r02.zip"
SHA256 = "55ba9a20d473dd5351c77342016956342c40375f3e073b65a43dc9db13ccc5c6"
# Only valid for the image above. GPT 'super' begins at sector 4096 and
# its single linear 'system' extent starts another 2048 sectors in.
OFFSET = (4096 + 2048) * 512
LENGTH = 1636144 * 512
SYSTEM_SHA256 = "cea78da8aafa4ef03c4fd993c0b1df2592286f7e5752e66a4aead7e439457217"


def dump(folder, image, source, name):
    subprocess.run(["debugfs", "-R", f"dump {source} {name}", image], cwd=folder, check=True)
    if not (folder / name).stat().st_size:
        raise ValueError(source)


def extract(archive, folder):
    if digest(archive) != SHA256:
        raise ValueError("Unexpected Android SDK image")
    system = folder / "system.ext4"
    with ZipFile(archive) as sdk, sdk.open("arm64-v8a/system.img") as src, system.open("wb") as dst:
        src.seek(OFFSET)
        remaining = LENGTH
        while remaining:
            block = src.read(min(remaining, 1024 * 1024))
            if not block:
                raise EOFError("Short system partition")
            dst.write(block)
            remaining -= len(block)
    if digest(system) != SYSTEM_SHA256:
        raise ValueError("Unexpected system partition")
    dump(folder, system, "/system/apex/com.android.runtime.apex", "runtime.apex")
    with ZipFile(folder / "runtime.apex") as apex, apex.open("apex_payload.img") as src:
        with (folder / "runtime.img").open("wb") as dst:
            shutil.copyfileobj(src, dst)
    for src in ("/bin/linker64", "/lib64/bionic/libc.so", "/lib64/bionic/libdl.so",
                "/lib64/bionic/libm.so"):
        dump(folder, "runtime.img", src, Path(src).name)
    (folder / "linker64").chmod(0o755)


def main(artifact):
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        archive = folder / "sdk.zip"
        subprocess.run(["curl", "-fsSL", "--retry", "3", "-o", archive, URL], check=True)
        extract(archive, folder)
        # Use the same restricted process mode for both programs. Android
        # can then re-raise SIGABRT without a system debuggerd service.
        subprocess.run(["setpriv", "--no-new-privs", sys.executable,
                        Path(__file__).with_name("android_qemu.py"), artifact, folder,
                        "--output", artifact / "comparisons.json"], check=True)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
