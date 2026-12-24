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
names=(prev word)
if [[ -d capstone-start ]]; then names+=(start); fi
for name in "${names[@]}"; do
  opts=()
  targets=(world records)
  if [[ $name != next || ${ALL_TEMPLATES:-0} == 1 ]]; then
    opts+=(-DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON)
  fi
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DRIVALS="$PWD/rivals" "${opts[@]}" >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --parallel 4 --target "${targets[@]}" >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  cp build/$name/world build/world-$name
  for backend in arm64 armel armhf ppc64el riscv64; do
    build/$name/records "$backend" samples/$backend-bash.text
  done >evidence/records-$name.txt
done
diff -u evidence/records-{prev,word}.txt
diff -u evidence/records-{prev,start}.txt
test "$(wc -l <evidence/records-prev.txt)" -eq 40
if [[ $(uname -m) == aarch64 ]]; then
  python3 -I tools/variants.py
fi
sha256sum build/world-* >>evidence/rivals.txt
# Keep the synthetic AVX2/FMA section separate from whole application inputs.
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
taskset -c 0 python3 -I tools/phases.py | tee evidence/table.txt
