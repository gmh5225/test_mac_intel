#!/bin/bash
set -euo pipefail
mkdir -p evidence
git init -q capstone
git -C capstone config core.autocrlf false
for pair in $CAPSTONE_REFS; do
  if [[ ${pair%%=*} == word ]]; then word=${pair#*=}; fi
done
git -C capstone fetch -q --depth 3 https://github.com/NeverSight/capstone.git "$word"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$word"
test "$(git -C capstone rev-parse HEAD)" = "3fffb760eaa9267648bd44efdceaeadb75b46ebf"
test "$(git -C capstone rev-parse 'HEAD^~1')" = "38f1912cc5390857252f50c9799584a7003df4a7"
test "$(git -C capstone rev-parse 'HEAD^~1^{tree}')" = "cb2e0a0339eb5ecdcf118efb1f507817494f2465"
test "$(git -C capstone cat-file -p HEAD^~1 |grep '^parent ')" = "parent 5a475d4601b93243f11d50eb6eec5d8d03f4416d
parent 96db04d72b58aa431e65cd82b62c1b3b8b22ab61"
test "$(git -C capstone write-tree)" = "32dc9b94f6d1e16c5b1d5b35b540609f2e57ce18"
echo "96db04d72b58aa431e65cd82b62c1b3b8b22ab61" >evidence/flag.txt
python3 -I -c 'import json,sys;sys.stdout.buffer.write(json.load(open("contracts/delta.json")).encode("utf-8"))' |git -C capstone apply --index --whitespace=error -
test "$(git -C capstone write-tree)" = "365f547318ed4cedc5038c2175588fa8bdc55e39"
git -C capstone diff --cached --check
for util in riscv_gpr_print riscv_mapping_counts; do
  python3 -I "capstone/suite/synctools/$util.py" --check
done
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
