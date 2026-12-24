#!/bin/bash
# Compare public iterators with the same arch set and linker as the baseline.
set -euo pipefail
mkdir -p evidence build samples
{ lscpu; clang-18 --version; rustc --version; uname -a; } > evidence/host.txt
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
bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
names=(next prev word)
if [[ -d capstone-start ]]; then names+=(start); fi
for name in "${names[@]}"; do
  opts=()
  targets=(world records)
  if [[ $name != next || ${ALL_TEMPLATES:-0} == 1 ]]; then
    opts+=(-DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON)
    if [[ $name == word ]]; then targets+=(x86_verify x86_word_scan); fi
  fi
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DRIVALS="$PWD/rivals" "${opts[@]}" >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --parallel 4 --target "${targets[@]}" >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  cp build/$name/world build/world-$name
  for backend in arm64 armel armhf ppc64el riscv64; do
    build/$name/records "$backend" samples/$backend-bash.text
  done >evidence/records-$name.txt
done
build/word/capstone/x86_word_scan capstone-word/arch/X86/X86GenWordScan.inc --check
diff -u evidence/records-{next,prev}.txt
diff -u evidence/records-{next,word}.txt
if [[ -d capstone-start ]]; then diff -u evidence/records-{next,start}.txt; fi
test "$(wc -l <evidence/records-next.txt)" -eq 40
sha256sum build/world-* >> evidence/rivals.txt
check() { build/word/capstone/x86_verify "$@" --seed=12719 --threads=4 | tee -a evidence/verification.txt; }
check 16
check 32
check 64
# Stress 16-bit coverage on arbitrary input offsets, not a 16-bit timing sample.
check 16 samples/putty-pe32.text samples/i386-bash.text
check 32 samples/putty-pe32.text samples/i386-{bash,crypto,avcodec}.text
check 64 samples/putty-amd64.text samples/amd64-{bash,crypto,avcodec,openblas}.text
# Keep the synthetic AVX2/FMA section separate from whole application inputs.
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
if [[ ${CROSS_BACKENDS:-0} == 1 ]]; then
  taskset -c 0 python3 -I tools/crossover.py | tee evidence/cross.txt
  exit 0
fi
taskset -c 0 python3 -I tools/paired.py \
  x32:putty-pe32:iced:yaxpeax x64:putty-amd64:iced:yaxpeax \
  x64:amd64-bash:iced:yaxpeax x32:i386-bash:iced:yaxpeax \
  x64:amd64-crypto:iced x32:i386-crypto:iced \
  a64:arm64-bash a32:armel-bash t32:armhf-bash ppc:ppc64el-bash rv64:riscv64-bash \
  x32:i386-avcodec:iced x64:amd64-avcodec:iced x64:amd64-openblas:iced:yaxpeax \
  x64:putty-amd64-common:iced x32:i386-crypto-common:iced x64:amd64-crypto-common:iced \
  x64:simd64-synthetic:iced | tee evidence/table.txt
