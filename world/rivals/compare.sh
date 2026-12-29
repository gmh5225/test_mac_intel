#!/usr/bin/env bash
# Use the same project, pinned dependencies and inputs for both static archives.
set -euo pipefail
export CC=clang-18 CXX=clang++-18 CARGO_BUILD_JOBS=3
root=$PWD
mkdir -p evidence build
{ uname -a; lscpu |sed -n 's/^Model name: *//p'; lscpu; clang-18 --version; rustc --version; cmake --version; } |tee evidence/host.txt
bash rivals/fixtures.sh
printf 'de306dfcd6a989ae3e24d022828ae8f0dd8e5ddcc6e50383cc5a1c5421582e94  samples/scalar16.text\n' |sha256sum -c -
get() {
  local name=$1 repo=$2 head=$3
  git init -q "$name"
  git -C "$name" fetch -q --no-tags --depth=1 "https://github.com/$repo.git" "$head"
  git -C "$name" checkout -q --detach FETCH_HEAD
  test "$(git -C "$name" rev-parse HEAD)" = "$head"
  echo "$name $head" >>evidence/commits.txt
}
# Only the public benchmark subdirectory is needed from the main repository.
dev=dd83843c0406e4ae51cbd74e8072f96ad1573066
git init -q neverd
git -C neverd remote add origin https://github.com/NeverSight/NeverD.git
git -C neverd config remote.origin.promisor true
git -C neverd config remote.origin.partialclonefilter blob:none
git -C neverd sparse-checkout init --cone
git -C neverd sparse-checkout set tools/neverd-bench/decoder-comparison
git -C neverd fetch -q --filter=blob:none --no-tags --depth=1 origin "$dev"
git -C neverd checkout -q --detach "$dev"
tool="$root/neverd/tools/neverd-bench/decoder-comparison"
test "$(git -C neverd rev-parse HEAD:tools/neverd-bench/decoder-comparison)" = a0c058885a33d77adcd3877fdcedaf2869e90f51
echo "neverd $dev" >>evidence/commits.txt
for spec in $CAPSTONE_REFS;do get "capstone-${spec%%=*}" NeverSight/capstone "${spec#*=}";done
test "$(git -C capstone-perf rev-parse 'HEAD^{tree}')" = 32dc9b94f6d1e16c5b1d5b35b540609f2e57ce18
cp -R capstone-perf capstone-word
git -C capstone-word update-index --refresh
python3 -I -c 'import json; print(json.load(open("tools/trial.json")),end="")' |git -C capstone-word apply --index --whitespace=error
git -C capstone-word diff --cached --check
test "$(git -C capstone-word write-tree)" = "$(cat rivals/tree)"
echo "capstone-word $(cat rivals/tree)" >>evidence/commits.txt
python3 -I tools/putty.py |tee evidence/putty.txt
python3 -I rivals/samples.py
python3 -I - "$tool/compare.cpp" <<'CS_DERIVE' >build/read.cpp
"""Build a diagnostic from the same Capstone loop. All modes decode real
detail. Control only the *consumer*. Not a substitute for the stock trial."""
import sys
from pathlib import Path
def split(s):
 def replace(a,b,n=1):
  nonlocal s
  assert s.count(a)==n,(s.count(a),a)
  s=s.replace(a,b)
 def span(a,b,v):
  nonlocal s
  i=s.index(a);j=s.index(b,i)
  s=s[:i]+v+s[j:]
 span('#include <Zydis/','struct Result', '#include <capstone/capstone.h>\n\n')
 span('extern "C" void *iced_', 'static double process_cpu_ns','')
 span('static Result zydis_run', 'int main(', '')
 span('    std::string library','    unsigned bits', '''    const std::string library="capstone", mode_name="detail";
    const unsigned consume = std::stoul(argv[1]);
    if (consume > 7 || std::string(argv[2]) != "detail") throw std::runtime_error("consumer");
    const unsigned mode = 2;
''')
 span('    xed_tables_init();','    Result warm =', '''    auto run = [&](unsigned n) {
      return capstone_run(bytes.data(), bytes.size(), bits, mode, n, consume);
    };
''')
 replace('    iced_destroy(iced);\n','')
 replace('unsigned mode, unsigned repeats) {','unsigned mode, unsigned repeats, unsigned consume) {')
 replace('      if (mode) {','      if (consume & 1) {')
 replace('      if (mode == 2) {','      if (consume & 4) {')
 replace('        const auto &x = insn->detail->x86;', '''      }
      if (consume & 2) {
        const auto &x = insn->detail->x86;''')
 assert s.count('cs_regs_access(')==1 and s.count('cs_disasm_iter(')==1
 return s
if __name__=='__main__':
 print(split(Path(sys.argv[1]).read_text()),end='')
CS_DERIVE
echo "185c3887813858dfa5d0b144a3a92954f62dd905514d0ba7399ca189ccb0ccd9  build/read.cpp" |sha256sum -c -
native=()
if [[ $(uname -m) = x86_64 ]];then
  native+=(-DCAPSTONE_MIPS_PRECHECK_PRINTED_ALIAS=ON -DCAPSTONE_MIPS_FINAL_OUTPUT_TRIM=ON -DCAPSTONE_X86_NEAR_INDIRECT_OUTPUT=ON)
fi
for name in next word; do
  cmake -G Ninja -S "capstone-$name" -B "build/$name" -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_FLAGS_RELEASE='-O3 -DNDEBUG -fomit-frame-pointer -Wno-error=incompatible-pointer-types-discards-qualifiers' \
    -DCAPSTONE_ARCHITECTURE_DEFAULT=OFF -DCAPSTONE_{X86,ARM,AARCH64,PPC,RISCV,MIPS,SPARC,XTENSA}_SUPPORT=ON \
    -DCAPSTONE_BUILD_STATIC_LIBS=ON -DCAPSTONE_BUILD_SHARED_LIBS=OFF "${native[@]}" \
    -DCAPSTONE_BUILD_CSTOOL=OFF -DCAPSTONE_BUILD_LEGACY_TESTS=OFF -DCAPSTONE_BUILD_CSTEST=OFF \
    -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
  cmake --build "build/$name" --target capstone_static --parallel 3 >"build/$name/build.log" 2>&1 || { tail -30 "build/$name/build.log";exit 1; }
  ninja -C "build/$name" -t commands capstone_static >"evidence/$name-commands.txt"
  grep -q X86WordDecoder.c "evidence/$name-commands.txt"
  grep -q CAPSTONE_MIXED_NATIVE_OPERANDS "evidence/$name-commands.txt"
  "$CXX" -std=c++17 -O3 -DNDEBUG -I"capstone-$name/include" build/read.cpp "build/$name/libcapstone.a" -o "build/read.$name"
done
sha256sum rivals/fixtures.sh rivals/samples.py rivals/compare.sh tools/trial.json build/{word,next}/libcapstone.a build/read.* >evidence/sha256.txt
taskset -c "$(python3 -I -c 'import os; print(min(os.sched_getaffinity(0)))')" python3 -I -u - <<'CS_RACE' >evidence/consumers.jsonl
from pathlib import Path
from statistics import median
import sys,subprocess as sp,json,os,hashlib,random,math
def emit(obj):print(json.dumps(obj,separators=(',',':')),flush=True)
cpus=sorted(os.sched_getaffinity(0))
assert len(cpus)==1
rng=random.Random(12719122)
corpus=json.loads(Path('evidence/corpus.json').read_text())
assert len(corpus)==13
names=[Path('build')/('read.'+k)for k in ('next','word')]
assert all(v.is_file() and os.access(v,os.X_OK)for v in names)
keys=[p.name.removeprefix('read.')for p in names]
assert 'next'in keys and 'word'in keys and len(keys)==len(set(keys))
indices=[0,1,2,4,7]
trips=16
for item in corpus:
 p=Path('evidence')/item['path']
 b=p.read_bytes()
 def call(name,mask,reps):
  rec=json.loads(sp.check_output(['build/read.'+name,str(mask),'detail',str(item['bits']),str(reps),p]))
  assert rec['library']=='capstone'and rec['mode']=='detail'and rec['bits']==item['bits']and rec['repeats']==reps and rec['bytes']==len(b)
  return rec
 def timed(mask,reps,order):
  runs={k:call(k,mask,reps)for k in order}
  anchor=runs['next']
  for k,z in runs.items():
   assert all(z[a]==anchor[a]for a in ('instructions','rejected','boundary_hash','value_hash')),(k,z,anchor)
  return runs
 cal={i:timed(i,1,keys)for i in indices}
 assert len({(row['next']['instructions'],row['next']['rejected'],row['next']['boundary_hash']) for row in cal.values()})==1
 factors={i:max(1,math.ceil(92000000/min(z['cpu_ns']for z in cal[i].values())))for i in indices}
 rounds=[]
 for r in range(trips):
  masks=indices[:];rng.shuffle(masks)
  for mask in masks:
   order=keys[::1 if (r+mask)%2 else -1]
   runs=timed(mask,factors[mask],order)
   rounds.append((r,mask,runs))
 emit(dict(case=item,sha=hashlib.sha256(b).hexdigest(),cpus=cpus,cal=cal,factors=factors,rounds=rounds))
CS_RACE
test "$(wc -l < evidence/consumers.jsonl)" = 13
