#!/bin/bash
# Compare public iterators with the same arch set and linker as the baseline.
set -euo pipefail
mkdir -p evidence build samples
{ lscpu; clang-18 --version; uname -a; } > evidence/host.txt
export CC=clang-18 CXX=clang++-18
for ref in $CAPSTONE_REFS; do
  name=${ref%%=*}; commit=${ref#*=}
  git init -q capstone-$name
  git -C capstone-$name fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$commit"
  git -C capstone-$name checkout -q FETCH_HEAD
  test "$(git -C capstone-$name rev-parse HEAD)" = "$commit"
  echo "capstone-$name $commit" >> evidence/rivals.txt
done
python3 -I tools/putty.py | tee evidence/putty.txt
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel ppc64el riscv64 | tee evidence/samples.txt
cp samples/manifest*.json evidence/
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
for name in parent base arm; do
  bash tools/build_capstone.sh "capstone-$name" "build/$name" \
    -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
  lib="build/$name/libcapstone.a"
  "$CC" -O2 -DNDEBUG -I"capstone-$name/include" bench/records.c "$lib" -lcrypto -o "build/check-$name"
  for backend in armel armhf arm64 ppc64el riscv64; do
    "build/check-$name" "$backend" "samples/$backend-bash.text"
  done >"evidence/records-$name.txt"
done
diff -u evidence/records-{base,parent}.txt
diff -u evidence/records-{base,arm}.txt
"$CXX" -std=c++17 -O2 -DNDEBUG -Icapstone-base/include -c bench/arm_only.cpp -o build/client.o
python3 -I tools/variants.py
sha256sum build/world-* >evidence/hashes.txt
taskset -c 0 python3 -I tools/phases.py | tee evidence/table.txt
