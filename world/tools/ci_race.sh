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
apply_trial word start rex 6f8a81bf652a30f708aac4f91ae9d978b9adb203
python3 -I tools/putty.py | tee evidence/putty.txt
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel ppc64el riscv64 | tee evidence/samples.txt
cp samples/manifest*.json evidence/
# Use both old full-stream sets plus the frozen AArch64 SQLite input.
python3 -I tools/fetch_samples.py samples arm64+sqlite |tee evidence/extra-samples.txt
cp samples/manifest-arm64+sqlite.json evidence/extra-arm64.json
python3 -I - <<'SCALAR'
from pathlib import Path
import hashlib
out = '\n'.join(
    "unsigned f%d(unsigned *a, unsigned n, unsigned v) { unsigned r=%d; "
    "for(unsigned i=0;i<n;i++){ unsigned x=a[i]; if(x&%d) r+=(x^%d)*v; "
    "else r^=(x>>%d)+v; v=(v<<3)|(v>>29); } return r; }"
    % (k, k, 1 + k % 13, k * 113 + 3, k % 11)
    for k in range(128)
)
assert hashlib.sha256(out.encode()).hexdigest() == '98e97b880dd6374552a6abfde363a018c3ad033117785e34e375a99c55f551cb'
Path('build/scalar.c').write_text(out)
SCALAR
for bits in 32 64; do
  clang-18 -target x86_64-unknown-linux-gnu -m$bits -O2 -ffreestanding -fno-vectorize -fno-slp-vectorize -fno-asynchronous-unwind-tables -c build/scalar.c -o build/scalar$bits.o
  llvm-objcopy-18 -O binary --only-section=.text build/scalar$bits.o samples/scalar$bits.text
done
sha256sum build/scalar.c samples/scalar{32,64}.text >evidence/scalar.txt
bash tools/get_rivals.sh rivals 2>&1 | tee -a evidence/rivals.txt
names=(next word perf)
if [[ -d capstone-start ]]; then names+=(start); fi
for name in "${names[@]}"; do
  opts=()
  targets=(world records)
  if [[ $name == next || $name == start ]]; then targets+=(stale); fi
  if [[ $name != next || ${ALL_TEMPLATES:-0} == 1 ]]; then
    opts+=(-DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON)
    if [[ $name == word || $name == start ]]; then targets+=(x86_verify x86_word_scan); fi
  fi
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE="$PWD/capstone-$name" -DRIVALS="$PWD/rivals" "${opts[@]}" >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --parallel 4 --target "${targets[@]}" >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  {
    build/$name/records arm64 samples/arm64-sqlite.text
    build/$name/records x32 samples/scalar32.text
    build/$name/records x64 samples/scalar64.text
    build/$name/records x32 samples/i386-bash.text
  } >"evidence/expanded-$name.txt"
  cp build/$name/world build/world-$name
  sha256sum build/world-$name >>evidence/binaries.sha256
  nm -Sn build/world-$name |grep -E 'cs_disasm_iter|_next|MCInst_MixedScan|cs_decode_full| [tT] (PPC|ARM|AArch64|RISCV)|map_implicit_|map_groups|printOperand|printRegName' >"evidence/$name.sym"
  for sample in putty-amd64 amd64-crypto amd64-openblas amd64-avcodec amd64-bash;do
    build/$name/records x64 samples/$sample.text
  done >evidence/amd64-$name.txt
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
  # Before the status fix: also compare unmodified reused slots.
  if [[ "$name" == next || "$name" == start ]]; then
  {
    build/$name/stale arm64 samples/arm64-sqlite.text
    build/$name/stale x32 samples/scalar32.text
    build/$name/stale x64 samples/scalar64.text
    build/$name/stale x32 samples/i386-bash.text
  } >"evidence/raw-expanded-$name.txt"
  for sample in putty-amd64 amd64-crypto amd64-openblas amd64-avcodec amd64-bash;do
    build/$name/stale x64 samples/$sample.text
  done >evidence/raw-amd64-$name.txt
  for backend in arm64 armel armhf ppc64el riscv64; do
    build/$name/stale "$backend" samples/$backend-bash.text
  done >evidence/raw-records-$name.txt
  for backend in armel armhf ppc64el riscv64; do
    build/$name/stale "$backend" "samples/$backend-sqlite.text"
  done >"evidence/raw-sqlite-$name.txt"
  # Includes reuse of sentinel-filled storage, not just successful decodes.
  for sample in putty-pe32 i386-crypto i386-avcodec; do
    build/$name/stale x32 samples/$sample.text
  done >evidence/raw-pe32-$name.txt
  fi
  if [[ "$name" == next ]]; then
    for backend in arm64 armel armhf ppc64el riscv64; do
      build/next/stale "$backend" samples/$backend-bash.text
    done >evidence/records-stale.txt
  fi
done
build/word/capstone/x86_word_scan capstone-word/arch/X86/X86GenWordScan.inc --check
build/start/capstone/x86_word_scan capstone-start/arch/X86/X86GenWordScan.inc --check
for records in expanded amd64 records sqlite pe32; do
  diff -u "evidence/raw-$records-next.txt" "evidence/raw-$records-start.txt"
done
for flavor in perf word start; do
  diff -u evidence/expanded-{next,$flavor}.txt
  diff -u evidence/pe32-{next,$flavor}.txt
  diff -u evidence/amd64-{next,$flavor}.txt
  diff -u evidence/sqlite-{next,$flavor}.txt
done
test "$(wc -l <evidence/pe32-next.txt)" -eq 24
test "$(wc -l <evidence/amd64-next.txt)" -eq 40
diff -u evidence/records-{next,word}.txt
diff -u evidence/records-{next,perf}.txt
if [[ -d capstone-start ]]; then diff -u evidence/records-{next,start}.txt; fi
test "$(wc -l <evidence/records-next.txt)" -eq 40
sha256sum build/world-* >> evidence/rivals.txt
cmake --build build/word --target audit >/dev/null
for name in putty-amd64 i386-crypto amd64-crypto; do
  bits=64; [[ "$name" != i386-crypto ]] || bits=32
  for profile in default intel; do
    unset AUDIT_INTEL
    if [[ "$profile" == intel ]]; then export AUDIT_INTEL=1; fi
    build/word/audit "$bits" "samples/$name.text" >"evidence/$profile-$name.text"
    diff -u "audit/$profile-$name.text" "evidence/$profile-$name.text"
  done
done
unset AUDIT_INTEL
check() { build/word/capstone/x86_verify "$@" --seed=12719 --threads=4 | tee -a evidence/verification.txt; }
check 16
check 32
check 64
# Stress 16-bit coverage on arbitrary input offsets, not a 16-bit timing sample.
check 16 samples/putty-pe32.text samples/i386-bash.text
check 32 samples/putty-pe32.text samples/i386-{bash,crypto,avcodec}.text
check 64 samples/putty-amd64.text samples/amd64-{bash,crypto,avcodec,openblas}.text
build/start/capstone/x86_verify 32 samples/putty-pe32.text samples/i386-{bash,crypto,avcodec}.text --seed=12719 --threads=4 | tee evidence/pe32verification.txt
build/start/capstone/x86_verify 64 samples/putty-amd64.text samples/amd64-{bash,crypto,avcodec,openblas}.text --seed=12719 --threads=4 | tee evidence/rexverification.txt
# Keep the synthetic AVX2/FMA section separate from whole application inputs.
python3 -I tools/simd_input.py
clang-18 -target x86_64-unknown-linux-gnu -O3 -mavx2 -mfma \
  -fno-asynchronous-unwind-tables -c build/simd.c -o build/simd.o
llvm-objcopy-18 -O binary --only-section=.text build/simd.o samples/simd64-synthetic.text
sha256sum build/simd.c samples/simd64-synthetic.text >evidence/synthetic.txt
for label in next perf word start; do
  build/$label/records x64 samples/simd64-synthetic.text >"evidence/simd-$label.txt"
  test "$(wc -l <"evidence/simd-$label.txt")" -eq 8
  diff -u evidence/simd-{next,$label}.txt
done
if [[ ${CROSS_BACKENDS:-0} == 1 ]]; then
  taskset -c 0 python3 -I tools/crossover.py | tee evidence/cross.txt
  exit 0
fi
taskset -c 0 python3 -I tools/paired.py \
  x32:putty-pe32:iced x64:putty-amd64:iced \
  x64:amd64-bash:iced x32:i386-bash:iced \
  x64:amd64-crypto:iced x32:i386-crypto:iced \
  a64:arm64-bash a32:armel-bash t32:armhf-bash ppc:ppc64el-bash rv64:riscv64-bash \
  x32:i386-avcodec:iced x64:amd64-avcodec:iced x64:amd64-openblas:iced \
  x64:simd64-synthetic:iced \
  x32:scalar32:iced x64:scalar64:iced a64:arm64-sqlite a32:armel-sqlite t32:armhf-sqlite ppc:ppc64el-sqlite rv64:riscv64-sqlite | tee evidence/table.txt
taskset -c 0 python3 -I - <<'BALANCE39'
"""Secondary replay only. Four-way Williams design balances order and transitions.
The original main paired benchmark is not altered or filtered."""
import itertools
import json
from collections import Counter
from pathlib import Path
from statistics import median
import subprocess

cases = (
    ("putty-pe32", "scan"), ("putty-pe32", "detail"), ("i386-crypto", "detail"),
    ("scalar32", "scan"), ("scalar32", "detail"), ("scalar64", "scan"),
    ("scalar64", "detail"), ("simd64-synthetic", "scan"), ("amd64-openblas", "detail"),
    ("armel-bash", "format"), ("armhf-bash", "format"), ("armhf-sqlite", "detail"),
    ("arm64-bash", "detail"), ("ppc64el-bash", "scan"), ("ppc64el-bash", "detail"),
    ("ppc64el-sqlite", "scan"), ("riscv64-bash", "scan"), ("riscv64-sqlite", "scan"),
    ("riscv64-bash", "detail")
)
# Per four-visit block, every label appears once at every position, each directed
# transition once and each pair of labels in either order twice.
def orders(index, labels):
    square = "0132 2310 1203 3021".split()
    for block in range(3):
        start = (index+block) % 4
        seqs = square[start:] + square[:start]
        for seq in seqs:
            yield [labels[int(j)] for j in seq]

def design(path, i, name, mode):
    ref = json.loads((path / (name + "-" + mode + ".json")).read_text())
    labels = ["word", "next", "perf", "iced" if "iced" in ref else "start"]
    assert all(len(ref[k]) == 12 for k in labels)
    # Use *one* repeat count, including for the slower implementation.
    step = min(median(r["cpu_ns"] / r["repeats"] for r in ref[k]) for k in labels)
    n = max(1, round(90000000 / step))
    return n, ref, list(orders(i, labels))

def validate(row, base, n):
    assert all(row[k] == base[k] for k in ("ok","bad","sum","bytes","lib","arch","mode")), (row, base)
    assert row["repeats"] == n and min(row["cpu_ns"],row["wall_ns"]) > 0

def replay(root):
    path = root/"evidence"
    with (path/"balanced.jsonl").open("x") as out:
        for i,(name, mode) in enumerate(cases):
            n, ref, design_rows = design(path, i, name, mode)
            for j,order in enumerate(design_rows):
                batch = []
                for label in order:
                    base = ref[label][0]
                    client = "next" if label=="iced" else label
                    cmd = [str(root/"build"/("world-"+client)),base["lib"],base["arch"],mode,str(n),
                           str(root/"samples"/(name+".text"))]
                    row = json.loads(subprocess.check_output(cmd))
                    validate(row,base,n)
                    batch.append(row)
                print(json.dumps(dict(sample=name,mode=mode,visit=j,order=order,rows=batch)),file=out,flush=True)

if __name__=="__main__":
    replay(Path.cwd())

BALANCE39
