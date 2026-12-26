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
# The raw next, standalone flag fix, and merge result are three distinct libraries.
test "$(git -C capstone-start rev-parse 'HEAD^{tree}')" = "b09dfd6f964d243dcf86837c6c336dfbde1b8daf"
test "$(git -C capstone-word rev-parse 'HEAD^{tree}')" = "41fa2e9cd2339b0a38ebd2ffdb3c29e6c7d48678"
git -C capstone-word fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312"
test "$(git -C capstone-word rev-parse FETCH_HEAD)" = "$(git -C capstone-next rev-parse HEAD)"
git -C capstone-start fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312"
git -C capstone-start diff --binary "8346b0ec5d49dae36a66a83fd1971689a1481312" HEAD | git -C capstone-word apply --index
tree=$(git -C capstone-word write-tree)
test "$tree" = "30b4db4c2b1efc53d0718a087d35e18cd37d9e71"
echo "combined-tree $tree" >> evidence/rivals.txt
python3 -I tools/fetch_samples.py samples ppc64el | tee evidence/samples.txt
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
  for backend in ppc64el; do
    build/$name/records "$backend" samples/$backend-bash.text
  done >evidence/records-$name.txt
done
test "$(wc -l <evidence/records-word.txt)" -eq 8
diff -u evidence/records-{next,word}.txt
python3 -I tools/variants.py
sha256sum build/world-* >>evidence/rivals.txt
taskset -c 0 python3 -I tools/phases.py | tee evidence/table.txt
