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
apply_trial perf word trial 4a231d9dcc3c06b8426a0dd811c2adff50aa8b9f
test "$(git -C capstone-next rev-parse 'HEAD^{tree}')" = "8cd04ff264a5e5956ea1e5728378602277c1ced3"
test "$ALL_TEMPLATES" = 1
bash tools/arch_fixtures.sh
python3 -I tools/extra_samples.py | tee evidence/extra.txt
bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
test "$(git -C rivals/iced rev-parse HEAD)" = "8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31"
# Do not rebuild the other decoders between variants. This is attribution,
# not the final product gate (which always uses independent full builds).
cd capstone-word
test "$(git write-tree)" = "$(cat ../tools/reader-tree)"
cd ..
cmake -S bench -B build/word -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCAPSTONE_SOURCE="$PWD/capstone-word" \
  -DRIVALS="$PWD/rivals" -DCAPSTONE_X86_WORD_TEMPLATES=ON \
  -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON > build/init.log 2>&1 || { tail -50 build/init.log; exit 1; }
function compile_reader {
  local name=$1
  cmake --build build/word --parallel 4 --target world records >"build/$name.log" 2>&1 || { tail -40 "build/$name.log"; exit 1; }
  grep -Eq 'RISCVInstPrinter.c|RISCVDisassembler.c' "build/$name.log"
  if test "$name" != word; then
    grep 'Building .*object' "build/$name.log" >"evidence/$name.units"
    if grep -Ev '/(cs|arch/ARM/ARMDetailInit|arch/RISCV/[^ ]+)\.c\.o$' "evidence/$name.units";then exit 12;fi
  fi
  cp build/word/world "build/world-$name"
  cp build/word/records "build/records-$name"
  sha256sum "build/world-$name" "build/records-$name" >>evidence/binaries.sha256
  nm -Sn "build/world-$name" | grep -E 'RISCV_LLVM_printInstruction|RISCV_set_alias_id|printOperand' >"evidence/$name.sym"
  llvm-objdump-18 --no-show-raw-insn -d --disassemble-symbols=RISCV_LLVM_printInstruction,RISCV_getInstruction,RISCV_set_alias_id,printOperand "build/world-$name" >"evidence/$name.asm" 2>/dev/null
  grep -q '<RISCV_LLVM_printInstruction>:' "evidence/$name.asm"
}
compile_reader word
grep -F ' -c ' build/word/compile_commands.json | grep -E 'RISCVInstPrinter.c|RISCVDisassembler.c' >evidence/commands.txt
python3 -I tools/reader.py --list > evidence/variants.txt
while read -r name;do
  python3 -I tools/reader.py "$name" >>evidence/inputs.txt
  compile_reader "$name"
done <evidence/variants.txt
git -C capstone-word restore --worktree -- arch/RISCV/RISCVInstPrinter.c arch/RISCV/RISCVDisassembler.c arch/RISCV/RISCVGenCompressedInstructionsInfo.inc
git -C capstone-word diff --exit-code
test "$(git -C capstone-word write-tree)" = "$(cat tools/reader-tree)"
taskset -c 0 python3 -I tools/reader.py --compare |tee evidence/measure.txt
