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
get zydis zyantific/zydis 4dccded0896c210b605fad30e14548870aa27ff3
get zydis/dependencies/zycore zyantific/zycore-c 958804c4e26e72d40ac328f8a11fe3dd043fb74f
get xed intelxed/xed 0bcb6237345c5066726dcc08b3d87928df3b5b26
get mbuild intelxed/mbuild 1b437e409221a2b5703b4d8896baa20d43e4ba1a
get iced NeverSight/iced 8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31
python3 -I tools/putty.py |tee evidence/putty.txt
python3 -I rivals/samples.py
cmake -G Ninja -S zydis -B build/zydis -DCMAKE_BUILD_TYPE=Release -DZYDIS_BUILD_TOOLS=OFF -DZYDIS_BUILD_EXAMPLES=OFF -DZYDIS_BUILD_TESTS=OFF
cmake --build build/zydis --parallel 3 >/dev/null
CARGO_TARGET_DIR="$root/build/iced" cargo build --locked --release --manifest-path "$root/rivals/Cargo.toml"
mkdir -p build/xed
(cd build/xed && python3 ../../xed/mfile.py --opt=3 --no-encoder --build-dir="$PWD/obj" --install-dir="$PWD/kit" install >build.log 2>&1 || { tail -25 build.log; exit 1; })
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
  cmake -G Ninja -S "$tool" -B "build/tools-$name" -DCMAKE_BUILD_TYPE=Release \
    -DCAPSTONE_SOURCE="$root/capstone-$name" -DCAPSTONE_LIBRARY="$root/build/$name/libcapstone.a" \
    -DZYDIS_SOURCE="$root/zydis" -DZYDIS_LIBRARY="$root/build/zydis/libZydis.a" -DZYCORE_LIBRARY="$root/build/zydis/zycore/libZycore.a" \
    -DXED_KIT="$root/build/xed/kit" -DXED_LIBRARY="$root/build/xed/kit/lib/libxed.a" -DICED_LIBRARY="$root/build/iced/release/libiced_compare.a"
  cmake --build "build/tools-$name" --parallel 2
done
sha256sum rivals/Cargo.* rivals/fixtures.sh rivals/samples.py rivals/records.py rivals/compare.sh tools/trial.json build/{word,next}/libcapstone.a build/zydis/{libZydis.a,zycore/libZycore.a} build/xed/kit/lib/libxed.a build/iced/release/libiced_compare.a build/tools-{word,next}/decoder-{compare,snapshot} >evidence/sha256.txt
python3 -I - <<'CS_SYS'
from pathlib import Path
import hashlib, io, subprocess as sp, tarfile, tempfile
dest=Path("samples")
def digest(b):
    return hashlib.sha256(b).hexdigest()
bootsha=digest
def generate(spec,dst):
 o=spec
 assert o['package'].startswith('https://deb.debian.org/debian/pool/main/s/syslinux/')
 assert o['package_sha256']=='2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9'
 with tempfile.TemporaryDirectory(dir=dst)as temp:
  p=Path(temp)/'data.deb'
  sp.run(['curl','-fsSL','--max-filesize','8000000','--proto','=https','--retry','3','--max-time','100','-o',p,o['package']],check=True)
  assert bootsha(p.read_bytes())==o['package_sha256']
  blob=p.read_bytes()
  assert blob[:8]==b'!<arch>\n'
  pos=8;data=None
  while pos+60<=len(blob):
   field=blob[pos:pos+16].decode().strip().rstrip('/')
   size=int(blob[pos+48:pos+58])
   assert size>=0 and pos+60+size<=len(blob)
   if field.startswith("data.tar."):
    assert data is None
    data=blob[pos+60:pos+60+size]
   pos+=60+size+(size&1)
  assert data
  with tarfile.open(fileobj=io.BytesIO(data))as td:
   for name in ('mbr','gptmbr'):
    item=o['images'][name]; m=td.getmember(item['member'])
    assert m.size==item['bytes']==440 and m.isfile()
    b=td.extractfile(m).read();assert bootsha(b)==item['binary_sha256']
    assert item['ranges']==[[0,31,31744],[31,(63 if name=='mbr' else 151),1567]]
    stream=b[:item['end']]
    assert len(stream)==(94 if name=='mbr' else 182)
    out=dst/('syslinux-'+name+'.text')
    if out.exists():assert out.read_bytes()==stream
    else:out.write_bytes(stream)
    print(name,len(stream),bootsha(stream))
  print('retire package',p.stat().st_size)


generate({'package': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux-common_6.04~git20190206.bf6db5b4+dfsg1-3.2_all.deb', 'source': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux_6.04~git20190206.bf6db5b4+dfsg1.orig.tar.xz', 'package_sha256': '2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9', 'source_sha256': '46169f43dabb5f6cb33a3f6fb79a61008179326756481845c0a42d429d0c5bee', 'images': {'mbr': {'member': './usr/lib/syslinux/mbr/mbr.bin', 'binary_sha256': '4746f74bc9b9d3d579c41988a4a29bb7ac932ad1c70470ea779ea161eb799b64', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 63, 1567]], 'end': 94}, 'gptmbr': {'member': './usr/lib/syslinux/mbr/gptmbr.bin', 'binary_sha256': 'd2a9081727f91f4c38494e52cdeb86ebd9009fead17a739effbad4011c581d1f', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 151, 1567]], 'end': 182}}},dest)
CS_SYS
cat >build/choices.json <<'CS_CHOICES'
{"base":"56f60d1f759f2186275425707974e03d24e564d4","path":"arch/X86/X86Legacy16Output.h","samples":{"scalar16":"de306dfcd6a989ae3e24d022828ae8f0dd8e5ddcc6e50383cc5a1c5421582e94","syslinux-mbr":"076ce84733599e4a8b9d3765a0571ebd363db0720080a16b6770f1b6760f25a6","syslinux-gptmbr":"69085dd31635968e526a7db6791fde00f2478a0d6f884e293aebfdcfcd2f87ee"},"variants":{"lsname135":{"tree":"2e2115d14c3fb99a28b4348a3a7b5646a2c8ce6d","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..e63a3623 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n"},"lstail135":{"tree":"91047bc3aff9bfc8d9ee5991b9e5ce3c2ac6283e","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..81c0c58e 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n \tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n"},"lspad135":{"tree":"a6a72bc51519c99c03851b29ce7fcdbb1e89b1e3","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..bca3dc8a 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,20 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tif (used == 8) {\n+\t\tchar value[16] = { 0 };\n+\t\tmemcpy(value, mnemonic, 8);\n+\t\tmemcpy(insn->mnemonic, value, sizeof(value));\n+\t\tmemset(insn->mnemonic + 16, 0, sizeof(insn->mnemonic) - 16);\n+\t} else {\n+\t\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n+\t\tmemcpy(insn->mnemonic, mnemonic, used);\n+\t}\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +225,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +234,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n"},"lspair135":{"tree":"3a54fe01ee00ffbdfd3ce0d140061a8015cfc94a","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..0f8f69d8 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -784,9 +784,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lssizes135":{"tree":"1b13b59f6cf66787231e658926163af0f9613e70","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..ab15afb0 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -642,13 +642,12 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n"},"lsprefix135":{"tree":"e8c8798274cd83096ad12e5a33a14ba89e44abc1","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..094215f5 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -642,14 +642,13 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n-\t\topcode = code[lead];\n+\t\tconst uint8_t next = code[lead];\n+\t\tconst bool both = next == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tif (both && size <= ++lead)\n+\t\t\treturn false;\n+\t\topcode = both ? code[lead] : next;\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n \tconst bool escaped = opcode == 0x0f;\n"},"lszero135":{"tree":"1b7346b723ebebdbc8ce11504d2af45c3806028b","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..2d7ffcf1 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -626,7 +626,7 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t/* Size prefixes have dedicated maps. A leading string operation or\n \t * segment override belongs to the unprojected part of map zero. */\n \tbool op32 = false, addr32 = false;\n-\tif ((opcode & 0xfe) != 0x66 && !plans->primary[0][opcode]) {\n+\tif ((opcode & 0xfe) != 0x66) {\n \t\tif ((opcode & 0xfe) == 0xa4 ||\n \t\t    (opcode == 0xf3 && size > 1 && (code[1] & 0xfe) == 0xa4))\n \t\t\treturn legacy16String(code, insn, detail,\n"},"lsfront135":{"tree":"5b2b90fbd27a13d1e38f43234dc2b35db077f203","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..f8c3a02c 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -626,7 +626,7 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t/* Size prefixes have dedicated maps. A leading string operation or\n \t * segment override belongs to the unprojected part of map zero. */\n \tbool op32 = false, addr32 = false;\n-\tif ((opcode & 0xfe) != 0x66 && !plans->primary[0][opcode]) {\n+\tif ((opcode & 0xfe) != 0x66) {\n \t\tif ((opcode & 0xfe) == 0xa4 ||\n \t\t    (opcode == 0xf3 && size > 1 && (code[1] & 0xfe) == 0xa4))\n \t\t\treturn legacy16String(code, insn, detail,\n@@ -642,14 +642,13 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n-\t\topcode = code[lead];\n+\t\tconst uint8_t next = code[lead];\n+\t\tconst bool both = next == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tif (both && size <= ++lead)\n+\t\t\treturn false;\n+\t\topcode = both ? code[lead] : next;\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n \tconst bool escaped = opcode == 0x0f;\n"},"lsfirst135":{"tree":"7c195c91e63294a2f9cc63fa94080b856038d8cb","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..b0ba6ccc 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -637,18 +637,19 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\tsegment = opcode >= 0x64 ? 5 + (opcode & 1) :\n \t\t\t\t\t\t   1 + ((opcode >> 3) & 3);\n \t\t\topcode = code[++lead];\n-\t\t}\n+\t\t} else if (opcode != 0x0f)\n+\t\t\treturn legacy16Immediate(code, size, insn, detail, 0, opcode,\n+\t\t\t\t\t\t false, false, att, 0);\n \t}\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n"},"lsearly135":{"tree":"2859bac8472eb25146054d69188dce404a53637a","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..407c46ad 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -637,7 +637,9 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\tsegment = opcode >= 0x64 ? 5 + (opcode & 1) :\n \t\t\t\t\t\t   1 + ((opcode >> 3) & 3);\n \t\t\topcode = code[++lead];\n-\t\t}\n+\t\t} else if (opcode != 0x0f)\n+\t\t\treturn legacy16Immediate(code, size, insn, detail, 0, opcode,\n+\t\t\t\t\t\t false, false, att, 0);\n \t}\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n"},"lssingle135":{"tree":"ce299003a21de7beea78ae002c4297da84957236","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..1ccfed10 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n@@ -784,9 +784,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lsload135":{"tree":"f4afdd475c80743d4eba3baffcccf72f5b517a9a","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..2f2dcd18 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -642,14 +642,13 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n-\t\topcode = code[lead];\n+\t\tconst uint8_t next = code[lead];\n+\t\tconst bool both = next == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tif (both && size <= ++lead)\n+\t\t\treturn false;\n+\t\topcode = both ? code[lead] : next;\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n \tconst bool escaped = opcode == 0x0f;\n@@ -784,9 +783,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lsboth135":{"tree":"4afa887950481e44eb7ff212c142e2fa1c05a095","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..465bd552 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n@@ -642,13 +642,12 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n"},"lsall135":{"tree":"814d3d5e56cc17b75657bf30c5ceb6093e3f0eaa","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..5c52cd37 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n@@ -642,13 +642,12 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n@@ -784,9 +783,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lshead135":{"tree":"7f816bbb4730ab916e9cc1785cc3aa6eece4605a","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..5f0f8eec 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n@@ -626,7 +626,7 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t/* Size prefixes have dedicated maps. A leading string operation or\n \t * segment override belongs to the unprojected part of map zero. */\n \tbool op32 = false, addr32 = false;\n-\tif ((opcode & 0xfe) != 0x66 && !plans->primary[0][opcode]) {\n+\tif ((opcode & 0xfe) != 0x66) {\n \t\tif ((opcode & 0xfe) == 0xa4 ||\n \t\t    (opcode == 0xf3 && size > 1 && (code[1] & 0xfe) == 0xa4))\n \t\t\treturn legacy16String(code, insn, detail,\n@@ -642,14 +642,13 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n-\t\topcode = code[lead];\n+\t\tconst uint8_t next = code[lead];\n+\t\tconst bool both = next == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tif (both && size <= ++lead)\n+\t\t\treturn false;\n+\t\topcode = both ? code[lead] : next;\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n \tconst bool escaped = opcode == 0x0f;\n@@ -784,9 +783,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lsclean135":{"tree":"7aa0fef6a07d41211377d73d0adb6dd665f3ee1c","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..722a975a 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -637,18 +637,19 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\tsegment = opcode >= 0x64 ? 5 + (opcode & 1) :\n \t\t\t\t\t\t   1 + ((opcode >> 3) & 3);\n \t\t\topcode = code[++lead];\n-\t\t}\n+\t\t} else if (opcode != 0x0f)\n+\t\t\treturn legacy16Immediate(code, size, insn, detail, 0, opcode,\n+\t\t\t\t\t\t false, false, att, 0);\n \t}\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n@@ -784,9 +785,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"},"lsfast135":{"tree":"5b67ed55efc74f8a134d8f7ea7c82511d12ab603","patch":"diff --git a/arch/X86/X86Legacy16Output.h b/arch/X86/X86Legacy16Output.h\nindex e00903d2..2859c020 100644\n--- a/arch/X86/X86Legacy16Output.h\n+++ b/arch/X86/X86Legacy16Output.h\n@@ -204,13 +204,13 @@ legacy16CopyBytes(cs_insn *insn, const uint8_t *code, unsigned length)\n \n static inline __attribute__((always_inline)) void\n legacy16Header(cs_insn *insn, const uint8_t *code, unsigned length, unsigned id,\n-\t       const char *mnemonic)\n+\t       const char *mnemonic, unsigned used)\n {\n \tinsn->id = id;\n \tinsn->size = (uint16_t)length;\n \tlegacy16CopyBytes(insn, code, length);\n-\tmemset(insn->mnemonic, 0, sizeof(insn->mnemonic));\n-\tmemcpy(insn->mnemonic, mnemonic, sizeof(legacy16_rows[0].mnemonic));\n+\tmemcpy(insn->mnemonic, mnemonic, used);\n+\tmemset(insn->mnemonic + used, 0, sizeof(insn->mnemonic) - used);\n \tmemset(insn->op_str, 0, sizeof(insn->op_str));\n }\n \n@@ -218,7 +218,7 @@ static inline __attribute__((always_inline)) void\n legacy16Record(cs_insn *insn, const uint8_t *code, unsigned length,\n \t       const Legacy16Row *row)\n {\n-\tlegacy16Header(insn, code, length, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, length, row->id, row->mnemonic, 8);\n }\n \n static bool legacy16String(const uint8_t *code, cs_insn *insn,\n@@ -227,7 +227,7 @@ static bool legacy16String(const uint8_t *code, cs_insn *insn,\n \tconst uint8_t opcode = code[rep];\n \tconst struct Legacy16String *row =\n \t\t&legacy16_strings[att][rep][opcode & 1];\n-\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic);\n+\tlegacy16Header(insn, code, 1 + rep, row->id, row->mnemonic, sizeof(row->mnemonic));\n \tmemcpy(insn->op_str, row->operands, sizeof(row->operands));\n \tif (detail) {\n \t\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));\n@@ -637,18 +637,19 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\tsegment = opcode >= 0x64 ? 5 + (opcode & 1) :\n \t\t\t\t\t\t   1 + ((opcode >> 3) & 3);\n \t\t\topcode = code[++lead];\n-\t\t}\n+\t\t} else if (opcode != 0x0f)\n+\t\t\treturn legacy16Immediate(code, size, insn, detail, 0, opcode,\n+\t\t\t\t\t\t false, false, att, 0);\n \t}\n \tif ((opcode & 0xfe) == 0x66) {\n \t\tif (size <= ++lead)\n \t\t\treturn false;\n-\t\taddr32 = opcode == 0x67;\n-\t\top32 = !addr32;\n-\t\tif (code[lead] == (opcode ^ 1)) {\n-\t\t\tif (size <= ++lead)\n-\t\t\t\treturn false;\n-\t\t\top32 = addr32 = true;\n-\t\t}\n+\t\tconst bool both = code[lead] == (opcode ^ 1);\n+\t\taddr32 = (opcode == 0x67) | both;\n+\t\top32 = (opcode == 0x66) | both;\n+\t\tlead += both;\n+\t\tif (size <= lead)\n+\t\t\treturn false;\n \t\topcode = code[lead];\n \t}\n \tunsigned plan = plans->primary[op32][opcode];\n@@ -784,9 +785,18 @@ legacy16Read(const uint8_t *code, size_t size, cs_insn *insn, cs_detail *detail,\n \t\t\t\t      [rm];\n \t\tconst struct X86SimpleRegister *a = first ? reg : other,\n \t\t\t\t\t       *b = first ? other : reg;\n-\t\tchar *out = legacy16Register(insn->op_str, a, att);\n-\t\tmemcpy(out, \", \", 2);\n-\t\tlegacy16Register(out + 2, b, att);\n+\t\tif (!att) {\n+\t\t\tuint32_t lhs, rhs;\n+\t\t\tmemcpy(&lhs, a->name, sizeof(lhs));\n+\t\t\tmemcpy(&rhs, b->name, sizeof(rhs));\n+\t\t\tconst uint64_t second = (uint64_t)rhs << 16 | 0x202c;\n+\t\t\tconst uint64_t pair = lhs | (second << (8 * a->length));\n+\t\t\tmemcpy(insn->op_str, &pair, sizeof(pair));\n+\t\t} else {\n+\t\t\tchar *out = legacy16Register(insn->op_str, a, att);\n+\t\t\tmemcpy(out, \", \", 2);\n+\t\t\tlegacy16Register(out + 2, b, att);\n+\t\t}\n \t\tif (detail) {\n \t\t\tlegacy16Detail(detail, row, opcode, mr, a->reg, b->reg);\n \t\t\tdetail->x86.encoding.modrm_offset = (uint8_t)at;\n"}}}
CS_CHOICES
python3 -I - <<'CS_PROBES'
"""Use the stock NeverD comparison and snapshot tools. Retain their exact
source, compiler flags and archive order. Only rebuild changed TU(s)."""
from pathlib import Path
import os,sys,hashlib,json,subprocess as sp,shutil
src=Path('capstone-word')
out=Path('evidence');build=Path('build/word')
tools=Path('build/tools-word')
def sha(path):
 with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def git(*a,**kw):return sp.check_output(['git','-C',src,*a],text=True,**kw).strip()
def run(*a,**kw):return sp.check_output(a,**kw)
def objects(target):return run('ninja','-C',target,'-t','commands')
def snaps(d):
 exe=d/'decoder-snapshot'
 res=[]
 for sample in files:
  for att in ('0','1'):
   for text,detail in (('0','0'),('0','1'),('1','0'),('1','1')):
    args=[str(exe),'16',att,text,detail,'0',str(sample)]
    proc=sp.run(args,stdout=sp.PIPE,stderr=sp.PIPE,check=True)
    assert proc.stdout and len(proc.stdout)<32*1024**2
    res.append([args[1:],json.loads(proc.stderr),len(proc.stdout),hashlib.sha256(proc.stdout).hexdigest()])
 return res
def save(k,d,lib,tree):
 assert snaps(d)==reference
 exe=Path('build')/('read.'+k)
 shutil.copyfile(d/'decoder-compare',exe)
 exe.chmod(0o755)
 assert sha(exe)==sha(d/'decoder-compare')
 report[k]=[tree,sha(lib),sha(exe)]
 print('checked',k,*report[k],len(reference),flush=True)
spec=json.loads(Path('build/choices.json').read_text())
files=[Path('samples')/(n+'.text')for n in spec['samples']]
for p,h in zip(files,spec['samples'].values()):assert sha(p)==h
reference=snaps(Path('build/tools-next'))
assert len(reference)==24
(out/'stock16.json').write_text(json.dumps(reference))
report={}
for k in ('next','word'):
 save(k,Path('build')/('tools-'+k),Path('build')/k/'libcapstone.a',run('git','-C','capstone-'+k,'write-tree',text=True).strip())
base=spec['base']
assert git('write-tree')==base==report['word'][0]==Path('rivals/tree').read_text().strip()
lib=build/'libcapstone.a'
members=run('ar','t',lib)
tools_commands=objects(tools)
(out/'stock-commands.txt').write_bytes(tools_commands)
for k,v in spec['variants'].items():
 path=spec['path']
 git('restore','--source='+base,'--staged','--worktree','--',path)
 assert git('write-tree')==base and not git('diff','--name-only')
 git('apply','--index','--whitespace=error','-',input=v['patch'])
 assert git('write-tree')==v['tree'] and not git('diff','--name-only')
 assert git('diff','--cached','--name-only',base)==path
 log=run('ninja','-C',build,'-j2','capstone_static',text=True)
 assert 'X86WordDecoder.c.o'in log and 'libcapstone.a'in log
 assert not any('Building 'in line and not any(p in line for p in ('X86WordDecoder.c.o','X86PublicPackedIterator.c.o')) for line in log.splitlines()),log
 assert run('ninja','-C',build,'-t','commands','capstone_static')==(out/'word-commands.txt').read_bytes()
 assert run('ar','t',lib)==members and objects(tools)==tools_commands
 link=run('ninja','-C',tools,'-j2','decoder-compare','decoder-snapshot',text=True)
 assert link.count('Linking ')==2 and 'Building ' not in link,link
 save(k,tools,lib,v['tree'])
(out/'choices.json').write_text(json.dumps(report))
CS_PROBES
taskset -c "$(python3 -I -c 'import os;print(min(os.sched_getaffinity(0)))')" python3 -I -u - <<'CS_BENCH' >evidence/consumers.jsonl
"""Diagnostic only: same executable path, reversed pairs and replicated
control. Pair every clock and mode; never compare varying walks."""
from pathlib import Path
import sys,subprocess as sp,json,os,hashlib,random,math
cpus=sorted(os.sched_getaffinity(0))
assert len(cpus)==1
rng=random.Random(12719136)
spec=json.loads(Path('build/choices.json').read_text())
info=json.loads(Path('evidence/choices.json').read_text())
keys=['next','word','echo',*spec['variants']]
assert list(info)==['next','word',*spec['variants']]and len(keys)==len(set(keys))
trips=16
target=Path('build/compare-test')
copies={}
for k,meta in info.items():
 p=Path('build')/('read.'+k);q=p.with_suffix('.copy-'+k)
 assert p.is_file()and os.access(p,os.X_OK)
 data=p.read_bytes()
 assert hashlib.sha256(data).hexdigest()==meta[2]
 with q.open('xb')as f:f.write(data)
 q.chmod(0o755)
 assert q.read_bytes()==data and not os.path.samefile(p,q)
 copies[k]=[p,q]
def select(key,r):
 if key=='echo':return 'word',(r//2+r//4)%2
 return key,(r//2)%2
def call(k,r,reps):
 key,idx=select(k,r)
 assert not target.exists()
 os.link(copies[key][idx],target)
 try:
  row=json.loads(sp.check_output([str(target),'capstone',mode,'16',str(reps),str(path)]))
 finally:target.unlink()
 assert row['library']=='capstone'and row['mode']==mode and row['bits']==16 and row['repeats']==reps and row['bytes']==path.stat().st_size
 assert min(row['cpu_ns'],row['wall_ns'])>0
 return row
def timed(r,reps,order):
 data={k:call(k,r,reps) for k in order}
 for row in data.values():
  assert all(row[a]==data['next'][a]for a in ['instructions','rejected','boundary_hash','value_hash'])
 return data
for sample,expected in spec['samples'].items():
 path=Path('samples')/(sample+'.text')
 assert hashlib.sha256(path.read_bytes()).hexdigest()==expected
 for mode in ['format','detail','scan']:
  scale=65000000 if mode=='format'else 43000000
  cal=timed(0,2,keys)
  reps=max(2,math.ceil(2*scale/min(x['cpu_ns']for x in cal.values())))
  rounds=[]
  for r in range(trips):
   if r%2==0:
    order=keys[:];rng.shuffle(order)
   else:order.reverse()
   rounds.append(timed(r,reps,order))
  print(json.dumps(dict(sample=sample,sha=expected,mode=mode,cpus=cpus,cal=cal,reps=reps,rounds=rounds),separators=(',',':')),flush=True)
for p,q in copies.values():q.unlink()
CS_BENCH
test "$(wc -l < evidence/consumers.jsonl)" = 9
