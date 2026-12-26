#!/bin/bash
set -euo pipefail
mkdir -p evidence
git init -q capstone
for pair in $CAPSTONE_REFS; do
  if [[ ${pair%%=*} == word ]]; then word=${pair#*=}; fi
done
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$word"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$word"
git -C capstone fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312" "eb35f92bf3a88b4b39822498f193141e7de37375"
test "$(git -C capstone rev-parse 'HEAD^{tree}')" = "8b14bfb69ba34d273b0434f47f622fe2ec31510e"
test "$(git -C capstone rev-parse 'eb35f92bf3a88b4b39822498f193141e7de37375^{tree}')" = "b09dfd6f964d243dcf86837c6c336dfbde1b8daf"
git -C capstone diff --binary "8346b0ec5d49dae36a66a83fd1971689a1481312" "eb35f92bf3a88b4b39822498f193141e7de37375" | git -C capstone apply --index
test "$(git -C capstone write-tree)" = "18ecad11925d536de38a7d04d50c369447a827f5"
echo "eb35f92bf3a88b4b39822498f193141e7de37375" >evidence/flag.txt
mkdir -p evidence
{ { git -C capstone rev-parse HEAD; git -C capstone write-tree; }; lscpu; clang-18 --version; } >evidence/host.txt
export CC=clang-18 CXX=clang++-18
cmake -G Ninja -S contracts -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="-ffunction-sections -fdata-sections" -DCMAKE_EXE_LINKER_FLAGS="-Wl,--gc-sections" \
  -DCAPSTONE_SOURCE="$PWD/capstone" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
cmake --build build --parallel 4 --target all x86_verify x86_word_scan
build/capstone/x86_word_scan capstone/arch/X86/X86GenWordScan.inc --check
for bits in 16 32 64; do
  build/capstone/x86_verify "$bits" --threads=3 --seed=12719 2>&1 | tee -a evidence/verification.txt
done
ctest --test-dir build --no-tests=error -V --output-on-failure --parallel 2 --output-junit "$PWD/evidence/contract.xml" 2>&1 | tee evidence/contract.txt
