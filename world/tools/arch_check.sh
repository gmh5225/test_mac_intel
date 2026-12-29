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
# perf is the NeverD SDK pin with the constant tables. Check both fully rebuilt combinations.
test "$(git -C capstone-perf rev-parse 'HEAD^{tree}')" = 32dc9b94f6d1e16c5b1d5b35b540609f2e57ce18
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
  for util in riscv_gpr_print riscv_mapping_counts; do
    if test -f "capstone-$name/suite/synctools/$util.py";then
      python3 -I "capstone-$name/suite/synctools/$util.py" --check
    fi
  done
}
apply_trial perf word trial 434c7f8b315f71ad170517cbe4d678552cbb05b7
apply_trial word isolated isolated 4252c9113abc9e813419aed38fc539a1d5c45bfd
test "$(git -C capstone-next rev-parse 'HEAD^{tree}')" = "8cd04ff264a5e5956ea1e5728378602277c1ced3"
test "$ALL_TEMPLATES" = 1
bash tools/arch_fixtures.sh
python3 -I tools/extra_samples.py | tee evidence/extra.txt
python3 -I tools/putty.py | tee evidence/putty.txt
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel ppc64el riscv64 | tee evidence/samples.txt
cp samples/manifest*.json evidence/
# Use both old full-stream sets plus the frozen AArch64 SQLite input.
python3 -I tools/fetch_samples.py samples arm64+sqlite |tee evidence/extra-samples.txt
cp samples/manifest-arm64+sqlite.json evidence/extra-arm64.json
bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
test "$(git -C rivals/iced rev-parse HEAD)" = "8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31"
for name in next isolated word; do
  targets=(world records x86_verify x86_word_scan)
  if test "$name" != word; then targets+=(stale);fi
  opts=(-DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON)
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DRIVALS="$PWD/rivals" "${opts[@]}" >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --parallel 4 --target "${targets[@]}" >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  build/$name/capstone/x86_word_scan capstone-$name/arch/X86/X86GenWordScan.inc --check
  cp build/$name/world build/world-$name
  sha256sum build/world-$name build/$name/records >>evidence/binaries.sha256
  nm -Sn build/world-$name|grep -E 'cs_disasm_iter|[tT] (Mips|Xtensa|Sparc|ARM|AArch64|PPC|RISCV)' >"evidence/$name.sym"
done
for bits in 16 32 64; do
  build/isolated/capstone/x86_verify "$bits" --seed=12719 --threads=4 | tee -a evidence/isolated.txt
done
taskset -c 0 python3 -I tools/arch_pairs.py 2>&1|tee evidence/measure.txt
