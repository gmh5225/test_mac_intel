set -euo pipefail
mkdir -p samples build
python3 -I - <<'SCALAR'
from pathlib import Path
import hashlib
out = '\n'.join(
    "unsigned f%d(unsigned *a, unsigned n, unsigned v) { unsigned r=%d; "
    "for(unsigned i=0;i<n;i++){ unsigned x=a[i]; if(x&%d) r+=(x^%d)*v; "
    "else r^=(x>>%d)+v; v=(v<<3)|(v>>29); } return r; }"
    % (k, k, 1 + k % 13, k * 113 + 3, k % 11)
    for k in range(128)
)
assert hashlib.sha256(out.encode()).hexdigest() == '98e97b880dd6374552a6abfde363a018c3ad033117785e34e375a99c55f551cb'
Path('build/scalar.c').write_text(out)
SCALAR
for bits in 16 32 64; do
  clang-18 -target x86_64-unknown-linux-gnu -m$bits -O2 -ffreestanding -fno-vectorize -fno-slp-vectorize -fno-asynchronous-unwind-tables -c build/scalar.c -o build/scalar$bits.o
  llvm-objcopy-18 -O binary --only-section=.text build/scalar$bits.o samples/scalar$bits.text
done
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum -c - <<'CHECK'
98e97b880dd6374552a6abfde363a018c3ad033117785e34e375a99c55f551cb  build/scalar.c
4695da0079911baa99ba95efbf2b53bf2aeb82a1074ba84ee0d73267c44ff9f3  samples/scalar32.text
4059a663a92deab7f25d98a613f983914ebbd9ed3116670d259d0641851343a4  samples/scalar64.text
CHECK
sha256sum -c - <<'CHECK'
c0c4708476c48bb25a34037461ce232e7c02e48fd270582f6054e06878f68d02  build/simd.c
77ee83b3689d2324a983245384364f70ee6fd527c6d6791266a87c6f8a520f89  samples/simd64-synthetic.text
CHECK
sha256sum samples/scalar16.text
