"""Stream the verified LLVM release through zstd with its long window enabled."""
from compression import zstd
from pathlib import Path
import shutil
import subprocess
import sys

archive, target = map(Path, sys.argv[1:])
with zstd.open(archive, "rb", options={zstd.DecompressionParameter.window_log_max: 31}) as decoded:
    with subprocess.Popen(["tar", "-xf", "-", "-C", target], stdin=subprocess.PIPE) as tar:
        with tar.stdin:
            shutil.copyfileobj(decoded, tar.stdin, 1024 * 1024)
        if tar.wait():
            raise SystemExit("tar could not unpack the decoded LLVM distribution")
