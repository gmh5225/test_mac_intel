#!/bin/bash
set -euo pipefail
mkdir -p evidence build samples
{ lscpu; clang-18 --version; uname -a; } >evidence/host.txt
export CC=clang-18 CXX=clang++-18
if [[ -n "${PROBE_CPU:-}" ]] && ! grep -E '^Model name:' evidence/host.txt | grep -Eq "$PROBE_CPU"; then echo 'not a targeted CPU' >evidence/not-measured; exit 0; fi
for ref in $CAPSTONE_REFS; do
  name=${ref%%=*}; commit=${ref#*=}
  git init -q capstone-$name
  git -C capstone-$name fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$commit"
  git -C capstone-$name checkout -q FETCH_HEAD
  test "$(git -C capstone-$name rev-parse HEAD)" = "$commit"
  echo "capstone-$name $commit" >> evidence/rivals.txt
done
test "$(git -C capstone-word rev-parse 'HEAD^{tree}')" = 32dc9b94f6d1e16c5b1d5b35b540609f2e57ce18
python3 -I -c 'import json,sys;sys.stdout.write(json.load(open("tools/trial.json")))' | git -C capstone-word apply --index --whitespace=error -
test "$(git -C capstone-word write-tree)" = 365f547318ed4cedc5038c2175588fa8bdc55e39
git -C capstone-word -c user.name=CI -c user.email=ci@example.invalid commit -qm 'Materialize exact comparison inputs in detached build'
test "$(git -C capstone-word rev-parse 'HEAD^{tree}')" = 365f547318ed4cedc5038c2175588fa8bdc55e39
if [[ $USE_PUTTY == 1 ]];then python3 -I tools/putty.py | tee evidence/putty.txt;fi
python3 -I tools/fetch_samples.py
if [[ $USE_SIMD == 1 ]];then
 python3 -I tools/simd_input.py
 clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
 llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
 sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
fi
for name in next word; do
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON >build/$name.log 2>&1 || { tail -40 build/$name.log;exit 1; }
  cmake --build build/$name --parallel 4 --target world records >>build/$name.log 2>&1 || { tail -60 build/$name.log;exit 1; }
  cp build/$name/world build/world-$name
done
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
for bits in 32 64; do
  clang-18 -target x86_64-unknown-linux-gnu -m$bits -O2 -ffreestanding -fno-vectorize -fno-slp-vectorize -fno-asynchronous-unwind-tables -c build/scalar.c -o build/scalar$bits.o
  llvm-objcopy-18 -O binary --only-section=.text build/scalar$bits.o samples/scalar$bits.text
done
sha256sum build/scalar.c samples/scalar{32,64}.text >evidence/scalar.txt
python3 -I tools/rebuild.py
sha256sum build/world-* >>evidence/rivals.txt
taskset -c 0 python3 -I tools/timing.py | tee evidence/table.txt
