#!/bin/bash
# Compare public iterators with the same arch set and linker as the baseline.
set -euo pipefail
mkdir -p evidence build samples
{ lscpu; clang-18 --version; rustc --version; uname -a; } > evidence/host.txt
# All non-V3 allocations are predeclared no-op controls, not measurements.
if ! grep -Eq '^Model name:[[:space:]]+Neoverse-V3[[:space:]]*$' evidence/host.txt; then
  printf 'allocation is not V3; no timing attempted\n' >evidence/not-v3.txt
  exit 0
fi
export CC=clang-18 CXX=clang++-18
for ref in $CAPSTONE_REFS; do
  name=${ref%%=*}; commit=${ref#*=}
  git init -q capstone-$name
  git -C capstone-$name fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$commit"
  git -C capstone-$name checkout -q FETCH_HEAD
  test "$(git -C capstone-$name rev-parse HEAD)" = "$commit"
  echo "capstone-$name $commit" >> evidence/rivals.txt
done
test "$(git -C capstone-word rev-parse 'HEAD^{tree}')" = cb2e0a0339eb5ecdcf118efb1f507817494f2465
python3 -I tools/putty.py | tee evidence/putty.txt
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel ppc64el riscv64 | tee evidence/samples.txt
cp samples/manifest*.json evidence/

bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
names=(next word)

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
test "$(wc -l <evidence/records-word.txt)" -eq 40
diff -u evidence/records-{next,word}.txt
# Keep the synthetic AVX2/FMA section separate from whole application inputs.
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
python3 -I tools/isolate31.py
sha256sum build/world-* >>evidence/rivals.txt
taskset -c 0 python3 -I tools/isotime31.py | tee evidence/table.txt
