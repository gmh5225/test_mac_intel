#!/bin/bash
# Compare public iterators with the same arch set and linker as the baseline.
set -euo pipefail
mkdir -p evidence build samples
{ lscpu; clang-18 --version; rustc --version; uname -a; } > evidence/host.txt
if [[ $(uname -m) != x86_64 ]];then echo 'no ELF64-x86 trace on Arm' >evidence/not-measured;exit 0;fi
export CC=clang-18 CXX=clang++-18
for ref in $CAPSTONE_REFS; do
  name=${ref%%=*}; commit=${ref#*=}
  git init -q capstone-$name
  git -C capstone-$name fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$commit"
  git -C capstone-$name checkout -q FETCH_HEAD
  test "$(git -C capstone-$name rev-parse HEAD)" = "$commit"
  echo "capstone-$name $commit" >> evidence/rivals.txt
done
# perf is NeverD's exact pin. Keep the V3-only length reader a separate arm.
test "$(git -C capstone-perf rev-parse 'HEAD^{tree}')" = cb2e0a0339eb5ecdcf118efb1f507817494f2465
apply_trial() {
  local base=$1 name=$2 file=$3 expected=$4
  cp -R "capstone-$base" "capstone-$name"
  # The copy has different inodes. Recheck working files against the staged tree.
  git -C "capstone-$name" update-index --refresh
  python3 -I -c 'import json,sys; print(json.load(open(sys.argv[1])),end="")' "tools/$file.json" | git -C "capstone-$name" apply --index
  local tree
  tree=$(git -C "capstone-$name" write-tree)
  echo "capstone-$name-tree $tree" >>evidence/rivals.txt
  test "$tree" = "$expected"
}
apply_trial perf word trial f4ba86aa22abda298faa3ed6a21c7397679f2f9d
apply_trial word start rex e09e17252face6fe926cdc430455ee2b0538c974
python3 -I tools/putty.py | tee evidence/putty.txt
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel ppc64el riscv64 | tee evidence/samples.txt
cp samples/manifest*.json evidence/
bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
names=(next word perf)
if [[ -d capstone-start ]]; then names+=(start); fi
for name in "${names[@]}"; do
  opts=()
  targets=(world records)
  if [[ $name == next ]]; then targets+=(stale); fi
  if [[ $name != next || ${ALL_TEMPLATES:-0} == 1 ]]; then
    opts+=(-DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON)
    if [[ $name == word || $name == start ]]; then targets+=(x86_verify x86_word_scan); fi
  fi
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DRIVALS="$PWD/rivals" "${opts[@]}" >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --parallel 4 --target "${targets[@]}" >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  cp build/$name/world build/world-$name
  for backend in arm64 armel armhf ppc64el riscv64; do
    build/$name/records "$backend" samples/$backend-bash.text
  done >evidence/records-$name.txt
  for backend in armel armhf ppc64el riscv64; do
    build/$name/records "$backend" "samples/$backend-sqlite.text"
  done >"evidence/sqlite-$name.txt"
  # Includes reuse of sentinel-filled storage, not just successful decodes.
  for sample in putty-pe32 i386-crypto i386-avcodec; do
    build/$name/records x32 samples/$sample.text
  done >evidence/pe32-$name.txt
  if [[ "$name" == next ]]; then
    for backend in arm64 armel armhf ppc64el riscv64; do
      build/next/stale "$backend" samples/$backend-bash.text
    done >evidence/records-stale.txt
  fi
done
build/word/capstone/x86_word_scan capstone-word/arch/X86/X86GenWordScan.inc --check
build/start/capstone/x86_word_scan capstone-start/arch/X86/X86GenWordScan.inc --check
for flavor in perf word start; do
  diff -u evidence/pe32-{next,$flavor}.txt
  diff -u evidence/sqlite-{next,$flavor}.txt
done
test "$(wc -l <evidence/pe32-next.txt)" -eq 24
diff -u evidence/records-{next,word}.txt
diff -u evidence/records-{next,perf}.txt
diff -u evidence/records-{next,start}.txt
sha256sum build/world-* >evidence/binaries.sha256
taskset -c 0 python3 -I tools/paired.py a64:arm64-bash ppc:ppc64el-bash ppc:ppc64el-sqlite |tee evidence/table.txt
taskset -c 0 python3 -I tools/same_reps.py |tee evidence/same-reps.txt
if ! command -v valgrind >/dev/null;then sudo apt-get -yqq install --no-install-recommends valgrind >/dev/null;fi
python3 -I tools/sparse_link_audit.py --world . --trace --trace-bytes 65536
sha256sum --check evidence/binaries.sha256
