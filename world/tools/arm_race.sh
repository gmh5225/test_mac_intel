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
# Capstone-only A/B; no rival timing or change of benchmark loop.
for name in next prev word; do
  bash tools/build_capstone.sh "capstone-$name" "build/$name" \
    -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
  lib="build/$name/libcapstone.a"
  "$CXX" -std=c++17 -O2 -DNDEBUG -I"capstone-$name/include" bench/arm_only.cpp "$lib" -o "build/world-$name"
  "$CC" -O2 -DNDEBUG -I"capstone-$name/include" bench/records.c "$lib" -lcrypto -o "build/check-$name"
  for backend in armel armhf arm64 ppc64el riscv64; do
    "build/check-$name" "$backend" "samples/$backend-bash.text"
  done >"evidence/records-$name.txt"
done
diff -u evidence/records-{next,prev}.txt
diff -u evidence/records-{next,word}.txt
taskset -c 0 python3 -I tools/paired.py \
  a32:armel-bash t32:armhf-bash a64:arm64-bash ppc:ppc64el-bash rv64:riscv64-bash \
  x32:putty-pe32 x64:putty-amd64 x64:amd64-openblas | tee evidence/table.txt
