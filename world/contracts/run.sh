#!/bin/bash
set -euo pipefail
mkdir -p evidence
git init -q capstone
git -C capstone config core.autocrlf false
for pair in $CAPSTONE_REFS; do
  if [[ ${pair%%=*} == word ]]; then word=${pair#*=}; fi
done
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$word"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$word"
git -C capstone fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312" "96db04d72b58aa431e65cd82b62c1b3b8b22ab61"
test "$(git -C capstone rev-parse 'HEAD^{tree}')" = "7255ddd0f6419a05b5323f8f5061097ed1a0faf3"
test "$(git -C capstone rev-parse '96db04d72b58aa431e65cd82b62c1b3b8b22ab61^{tree}')" = "9e5cd6eae4192b58855bd18ffd339951cde41667"
git -C capstone diff --binary "8346b0ec5d49dae36a66a83fd1971689a1481312" "96db04d72b58aa431e65cd82b62c1b3b8b22ab61" | git -C capstone apply --index
test "$(git -C capstone write-tree)" = "cb2e0a0339eb5ecdcf118efb1f507817494f2465"
echo "96db04d72b58aa431e65cd82b62c1b3b8b22ab61" >evidence/flag.txt
python3 -I -c 'import json,sys;sys.stdout.buffer.write(json.load(open("contracts/delta.json")).encode("utf-8"))' |git -C capstone apply --index --whitespace=error -
test "$(git -C capstone write-tree)" = "47b5769a6ff24ec61c5f96e7bbfc7c198de40f8b"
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
