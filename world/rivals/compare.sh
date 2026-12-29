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
cat >build/choices.json <<'CS_CHOICES'
{"base":"56f60d1f759f2186275425707974e03d24e564d4","paths":["arch/X86/X86Mapping.c"],"variants":{"ralast125":{"tree":"71c83e4c99dd28e4204a3d02648c81bd061ce128","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..fccd8c54 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11931,11 +11931,13 @@ const uint8_t *X86_get_op_access(cs_struct *h, unsigned int id,\n static inline bool hasAccessRegister(const uint16_t *regs, unsigned int count,\n \t\t\t\t     unsigned int id)\n {\n-\twhile (count) {\n-\t\tif (regs[--count] == id)\n-\t\t\treturn true;\n+\tif (count > 1) {\n+\t\tdo {\n+\t\t\tif (regs[--count] == id)\n+\t\t\t\treturn true;\n+\t\t} while (count > 1);\n \t}\n-\treturn false;\n+\treturn count && regs[0] == id;\n }\n \n void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n"},"rasource125":{"tree":"3d1a9a8d29d5c6574a85d265606380152cfd6bd5","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..a517ccf8 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11976,6 +11976,13 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t\t}\n \t\t\t++op;\n \t\t\t--remaining;\n+\t\t\tif (remaining && op->type == X86_OP_REG &&\n+\t\t\t    op->access == CS_AC_READ) {\n+\t\t\t\tif (!read_count || regs_read[0] != op->reg)\n+\t\t\t\t\tregs_read[read_count++] = op->reg;\n+\t\t\t\t++op;\n+\t\t\t\t--remaining;\n+\t\t\t}\n \t\t} else if (op->type == X86_OP_MEM &&\n \t\t\t   op->mem.segment == X86_REG_INVALID &&\n \t\t\t   op->mem.index == X86_REG_INVALID) {\n@@ -11984,6 +11991,13 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t\t\tregs_read[0] = op->mem.base;\n \t\t\t++op;\n \t\t\t--remaining;\n+\t\t\tif (remaining && op->type == X86_OP_REG &&\n+\t\t\t    op->access == CS_AC_READ) {\n+\t\t\t\tif (!read_count || regs_read[0] != op->reg)\n+\t\t\t\t\tregs_read[read_count++] = op->reg;\n+\t\t\t\t++op;\n+\t\t\t\t--remaining;\n+\t\t\t}\n \t\t}\n \t}\n \n"},"rabase125":{"tree":"bedcaf07e2acf1dfab3829847d2184a2f2423bcc","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..245b48f0 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11977,8 +11977,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t\t++op;\n \t\t\t--remaining;\n \t\t} else if (op->type == X86_OP_MEM &&\n-\t\t\t   op->mem.segment == X86_REG_INVALID &&\n-\t\t\t   op->mem.index == X86_REG_INVALID) {\n+\t\t\t   !(op->mem.segment | op->mem.index)) {\n \t\t\tread_count = op->mem.base != X86_REG_INVALID;\n \t\t\tif (read_count)\n \t\t\t\tregs_read[0] = op->mem.base;\n"},"radirect125":{"tree":"4ac9a36647c60e67c7272157d5676b31f69f721a","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..1305b0cc 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11989,8 +11989,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \n \t// explicit registers\n \tfor (; remaining; --remaining, ++op) {\n-\t\tswitch ((int)op->type) {\n-\t\tcase X86_OP_REG:\n+\t\tif (op->type == X86_OP_REG) {\n \t\t\tif ((op->access & CS_AC_READ) &&\n \t\t\t    !hasAccessRegister(regs_read, read_count,\n \t\t\t\t\t       op->reg)) {\n@@ -12003,8 +12002,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t\t\tregs_write[write_count] = op->reg;\n \t\t\t\twrite_count++;\n \t\t\t}\n-\t\t\tbreak;\n-\t\tcase X86_OP_MEM:\n+\t\t} else if (op->type == X86_OP_MEM) {\n \t\t\t// registers appeared in memory references always being read\n \t\t\tif ((op->mem.segment != X86_REG_INVALID)) {\n \t\t\t\tregs_read[read_count] = op->mem.segment;\n@@ -12022,8 +12020,6 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t\t\tregs_read[read_count] = op->mem.index;\n \t\t\t\tread_count++;\n \t\t\t}\n-\t\tdefault:\n-\t\t\tbreak;\n \t\t}\n \t}\n \n"},"rawrite125":{"tree":"694bce916a70ec30fddc59432fde890bd62f812d","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..4b97a5ef 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11953,14 +11953,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t// implicit registers\n \tif ((read_count | write_count) != 0) {\n \t\tcopyImplicitRegisters(regs_read, detail->regs_read, read_count);\n-\t\tif (write_count == 2)\n-\t\t\tmemcpy(regs_write, detail->regs_write,\n-\t\t\t       2 * sizeof(*regs_write));\n-\t\telse if (write_count == 1)\n-\t\t\tregs_write[0] = detail->regs_write[0];\n-\t\telse\n-\t\t\tcopyImplicitRegisters(regs_write, detail->regs_write,\n-\t\t\t\t\t      write_count);\n+\t\tcopyImplicitRegisters(regs_write, detail->regs_write, write_count);\n \t} else if (remaining) {\n \t\t/* With no implicit accesses the first register is new. A\n \t\t * memory operand without a segment or index adds at most\n"},"rasingle125":{"tree":"bef5b85fd9ebd2ff6c91499548955419600da017","patch":"diff --git a/arch/X86/X86Mapping.c b/arch/X86/X86Mapping.c\nindex ee71c9af..f9d7b24d 100644\n--- a/arch/X86/X86Mapping.c\n+++ b/arch/X86/X86Mapping.c\n@@ -11951,7 +11951,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \tunsigned int remaining = x86->op_count;\n \n \t// implicit registers\n-\tif ((read_count | write_count) != 0) {\n+\tif (read_count || write_count > 1) {\n \t\tcopyImplicitRegisters(regs_read, detail->regs_read, read_count);\n \t\tif (write_count == 2)\n \t\t\tmemcpy(regs_write, detail->regs_write,\n@@ -11961,18 +11961,21 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\telse\n \t\t\tcopyImplicitRegisters(regs_write, detail->regs_write,\n \t\t\t\t\t      write_count);\n-\t} else if (remaining) {\n-\t\t/* With no implicit accesses the first register is new. A\n-\t\t * memory operand without a segment or index adds at most\n-\t\t * one base read; leave complex addresses to the loop. */\n+\t} else {\n+\t\tif (write_count)\n+\t\t\tregs_write[0] = detail->regs_write[0];\n+\t\tif (!remaining)\n+\t\t\tgoto done;\n+\t\t/* Without implicit reads the first source is new, even\n+\t\t * for an instruction with an implicit destination. */\n \t\tif (op->type == X86_OP_REG) {\n \t\t\tif (op->access & CS_AC_READ) {\n \t\t\t\tregs_read[0] = op->reg;\n \t\t\t\tread_count = 1;\n \t\t\t}\n-\t\t\tif (op->access & CS_AC_WRITE) {\n-\t\t\t\tregs_write[0] = op->reg;\n-\t\t\t\twrite_count = 1;\n+\t\t\tif ((op->access & CS_AC_WRITE) &&\n+\t\t\t    (!write_count || regs_write[0] != op->reg)) {\n+\t\t\t\tregs_write[write_count++] = op->reg;\n \t\t\t}\n \t\t\t++op;\n \t\t\t--remaining;\n@@ -12027,6 +12030,7 @@ void X86_reg_access(const cs_insn *insn, cs_regs regs_read,\n \t\t}\n \t}\n \n+done:\n \t*regs_read_count = read_count;\n \t*regs_write_count = write_count;\n }\n"}}}
CS_CHOICES
python3 -I - <<'CS_VARIANTS'
"""Recompile the changed reader source without changing any flags or archive
member order. Every candidate starts from the complete baseline tree."""
from pathlib import Path
import os, sys, subprocess as sp,json,hashlib
source=Path('capstone-word')
build=Path('build/word')
def git(*args,**kw):
 return sp.check_output(['git','-C',source,*args],text=True,**kw).strip()
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def make(label,choice,paths):
 git('restore','--source='+base,'--staged','--worktree','--',*paths)
 assert git('write-tree')==base and not git('diff','--name-only')
 git('apply','--index','--whitespace=error','-',input=choice['patch'])
 assert git('write-tree')==choice['tree'] and not git('diff','--name-only')
 assert set(git('diff','--cached','--name-only',base).splitlines())<=set(paths)
 log=sp.check_output(['ninja','-C',build,'-j3','capstone_static'],text=True)
 print(label,choice['tree'],log,flush=True)
 assert 'X86Mapping.c.o'in log and 'libcapstone.a'in log
 assert not any('Building 'in line and 'X86Mapping.c.o'not in line for line in log.splitlines())
 assert sp.check_output(['ninja','-C',build,'-t','commands','capstone_static'])==Path('evidence/word-commands.txt').read_bytes()
 lib=build/'libcapstone.a'
 assert sp.check_output(['ar','t',lib])==members
 exe=Path('build')/('read.'+label)
 sp.run([os.environ['CXX'],'-std=c++17','-O3','-DNDEBUG','-Icapstone-word/include','build/read.cpp',lib,'-o',exe],check=True)
 return [choice['tree'],sha(lib),sha(exe)]
spec=json.loads(Path('build/choices.json').read_text())
base=spec['base']
assert git('write-tree')==base==Path('rivals/tree').read_text().strip()
members=sp.check_output(['ar','t',build/'libcapstone.a'])
rows={label:make(label,choice,spec['paths'])for label,choice in spec['variants'].items()}
Path('evidence/choices.json').write_text(json.dumps(rows))
CS_VARIANTS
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
names=[Path('build')/('read.'+k)for k in ('next', 'word', 'ralast125', 'rasource125', 'rabase125', 'radirect125', 'rawrite125', 'rasingle125')]
assert all(v.is_file() and os.access(v,os.X_OK)for v in names)
keys=[p.name.removeprefix('read.')for p in names]
assert 'next'in keys and 'word'in keys and len(keys)==len(set(keys))
# Test the same full consumer and identical input addresses within every
# implementation; never relink, realign or edit the selected executable.
from pathlib import Path
import os,hashlib
check=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
binpath=Path('build/read.test')
assert not binpath.exists()
copies={}
for name,path in zip(keys,names):
 raw=path.read_bytes()
 copies[name]=[path]
 for num in range(1,4):
  out=Path('build')/('reader-'+name+'-%d'%num)
  with out.open('xb')as f:f.write(raw)
  out.chmod(0o755)
  assert out.read_bytes()==raw
  copies[name].append(out)
assert len({x.stat().st_ino for paths in copies.values() for x in paths})==len(keys)*4
assert check(copies['word'][0])==check(copies['radirect125'][0])
def slots(visit):
 # Both labels for the same bytes share the very same inode on half the
 # calls, and use independent copies on half. Every pair is reversed.
 node=(visit//2)%4
 return {k:('word'if k=='radirect125'and (visit//8)%2==0 else k,node)for k in keys}
def launch(key,visit,args):
 k,n=slots(visit)[key]
 path=copies[k][n]
 os.link(path,binpath)
 try:
  assert os.path.samefile(path,binpath)
  return sp.check_output([str(binpath),*args])
 finally:binpath.unlink()
slot_info={k:[check(x) for x in paths]for k,paths in copies.items()}

indices=[7]
trips=32
for item in corpus:
 p=Path('evidence')/item['path']
 b=p.read_bytes()
 visit=0
 def call(name,mask,reps):
  rec=json.loads(launch(name,visit,[str(mask),'detail',str(item['bits']),str(reps),p]))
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
 factors={i:max(1,math.ceil(87000000/min(z['cpu_ns']for z in cal[i].values())))for i in indices}
 rounds=[]
 for r in range(trips):
  visit=r
  if r%2==0:
   order=keys[:]
   rng.shuffle(order)
  else:order=order[::-1]
  masks=indices[:]
  for mask in masks:
   runs=timed(mask,factors[mask],order)
   rounds.append((r,mask,runs))
 emit(dict(case=item,sha=hashlib.sha256(b).hexdigest(),cpus=cpus,cal=cal,factors=factors,rounds=rounds,sha_images=slot_info,copies=[slots(i) for i in range(trips)]))
for values in copies.values():
 for path in values[1:]:path.unlink()
CS_RACE
test "$(wc -l < evidence/consumers.jsonl)" = 13
