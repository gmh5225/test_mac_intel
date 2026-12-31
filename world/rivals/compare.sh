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
cat >build/choices.json <<'CS_CHOICES'
{"base":"365f547318ed4cedc5038c2175588fa8bdc55e39","samples":{"putty-pe32":"f9269b449a06aac5daf0082b2fd07fbb6bfad5d99a6864b6a584e3b71c010953","putty-amd64":"c000443a8b8924ed28e75eec48a68f7a77dbb09b41244c60313d4c84237d32ab","amd64-avcodec":"01f6a9e5973c10722a0b12469d1fa64da67a8b1d3781f425b3baee94f8b20221","amd64-bash":"27d988f69471c82927950a9d0843a776043e28f67f87513894dd31b8ebb327d0","amd64-crypto":"72487f4808cdad7824de40456d770f58429b91087aa8a06a4ea09f672b5eea8b","amd64-openblas":"9e6b25bd57a78df2d6cf9054691fec3305dc672d385baa6d4e66850572da69ab","i386-avcodec":"8a2846ee48d719d67c9799d30e269e3221b09b5198a0ab2e2cff3087549a6131","i386-bash":"24de124e269865cd4a41cc17635d28fa297f4aa374ebf1b0385ff30103e7879d","i386-crypto":"f5b92b7ce0365887e666b5c3ac5ddac42debcece34c43b2e5c00c602965f003f","simd64-synthetic":"77ee83b3689d2324a983245384364f70ee6fd527c6d6791266a87c6f8a520f89","scalar32":"4695da0079911baa99ba95efbf2b53bf2aeb82a1074ba84ee0d73267c44ff9f3","scalar64":"4059a663a92deab7f25d98a613f983914ebbd9ed3116670d259d0641851343a4"},"bits":{"putty-pe32":32,"putty-amd64":64,"amd64-avcodec":64,"amd64-bash":64,"amd64-crypto":64,"amd64-openblas":64,"i386-avcodec":32,"i386-bash":32,"i386-crypto":32,"simd64-synthetic":64,"scalar32":32,"scalar64":64},"variants":{"scvector189":{"tree":"2d36dad1502670316f089b42c92e339def055446","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex 2690b628..40347bb5 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1816,6 +1816,10 @@ static x86_word_iter X86_FUNCTION(select)(const cs_struct *handle)\n #if X86_WIDE\n \t\t\tif (__builtin_cpu_is(\"intel\"))\n \t\t\t\treturn X86_FUNCTION(nextSplitMap);\n+#endif\n+#if !X86_WIDE && !defined(__APPLE__)\n+\t\t\tif (__builtin_cpu_supports(\"avx2\"))\n+\t\t\t\treturn X86_FUNCTION(nextVector);\n #endif\n \t\t\treturn X86_FUNCTION(nextMasked);\n \t\t}\n"},"scwindow189":{"tree":"15da522e7c7df6e4d4f2c652880ce0f39545dd27","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex 40347bb5..157210b0 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1234,6 +1234,9 @@ WORD_INLINE uint32_t X86_FUNCTION(scan)(const uint8_t *code, uint32_t *result,\n \t\t\t\t\tbool split_map, bool masked)\n {\n \t(void)masked;\n+#if !X86_WIDE && defined(X86_MASKED)\n+\treturn X86_FUNCTION(scan_window)(code, result);\n+#endif\n #if !X86_WIDE && (defined(X86_MASKED) || \\\n \t\t  (defined(WORD_NEON) && !defined(X86_SVE_SCAN)))\n \t/* An ordinary i386 hit has a final length and ID. A SIB whose\n@@ -1816,10 +1819,6 @@ static x86_word_iter X86_FUNCTION(select)(const cs_struct *handle)\n #if X86_WIDE\n \t\t\tif (__builtin_cpu_is(\"intel\"))\n \t\t\t\treturn X86_FUNCTION(nextSplitMap);\n-#endif\n-#if !X86_WIDE && !defined(__APPLE__)\n-\t\t\tif (__builtin_cpu_supports(\"avx2\"))\n-\t\t\t\treturn X86_FUNCTION(nextVector);\n #endif\n \t\t\treturn X86_FUNCTION(nextMasked);\n \t\t}\n"},"hcpack198":{"tree":"bc1836a23f98fb9027f199f0754917fdce904e53","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex 157210b0..ec68f59d 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1234,9 +1234,6 @@ WORD_INLINE uint32_t X86_FUNCTION(scan)(const uint8_t *code, uint32_t *result,\n \t\t\t\t\tbool split_map, bool masked)\n {\n \t(void)masked;\n-#if !X86_WIDE && defined(X86_MASKED)\n-\treturn X86_FUNCTION(scan_window)(code, result);\n-#endif\n #if !X86_WIDE && (defined(X86_MASKED) || \\\n \t\t  (defined(WORD_NEON) && !defined(X86_SVE_SCAN)))\n \t/* An ordinary i386 hit has a final length and ID. A SIB whose\n@@ -1785,8 +1782,43 @@ X86_DEFINE_DECODERS(WideText, X86_TEXT)\n #pragma clang attribute pop\n #endif\n #ifdef X86_MASKED\n+#if !X86_WIDE\n+X86_MASKED X86_DEFINE_NEXT(Resolved, X86_ID, ID, true, false)\n+X86_MASKED WORD_OUTLINE bool\n+X86_FUNCTION(nextComplex)(csh ud, const uint8_t **code, size_t *size,\n+                          uint64_t *address, cs_insn *insn)\n+{\n+\treturn X86_FUNCTION(nextResolved)(ud, code, size, address, insn);\n+}\n+\n+X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n+                                                 size_t *size, uint64_t *address,\n+                                                 cs_insn *insn)\n+{\n+\tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n+\tconst size_t left = *size;\n+\tif (left < X86_READ_AHEAD)\n+\t\tgoto retry;\n+\tif (handle->disasm != X86_getInstruction ||\n+\t    handle->insn_id != X86_get_insn_id ||\n+\t    X86_FUNCTION(shared_cursors)(insn, size, address))\n+\t\tgoto retry;\n+\tconst uint8_t *at = *code;\n+\tuint16_t key;\n+\tmemcpy(&key, at, sizeof(key));\n+\tconst uint32_t item = x86_scan32.extent[key];\n+\tif (!item || item >= 0x8000)\n+\t\tgoto retry;\n+\tconst uint32_t length = item & 15;\n+\tconst uint32_t id = item >> 4;\n+\treturn X86_FUNCTION(commit_scan)(handle, code, size, address, insn,\n+\t\t\t\t\t at, left, id, length, true);\n+retry: {\n+\t__attribute__((musttail)) return X86_FUNCTION(nextComplex)(ud, code, size, address, insn);\n+\t}\n+}\n+#else\n X86_MASKED X86_DEFINE_NEXT(Masked, X86_ID, ID, true, false)\n-#if X86_WIDE\n X86_MASKED X86_DEFINE_NEXT(SplitMap, X86_ID, ID, true, true)\n #endif\n #if X86_WIDE || !defined(__APPLE__)\n"},"hcwide198":{"tree":"e67f3f827d28575fb00c5a57e522cfc4ee3fd12e","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex ec68f59d..cef9a0a1 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1807,10 +1807,15 @@ X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n \tuint16_t key;\n \tmemcpy(&key, at, sizeof(key));\n \tconst uint32_t item = x86_scan32.extent[key];\n-\tif (!item || item >= 0x8000)\n+\tif (!item || item >= 0xfc00)\n \t\tgoto retry;\n-\tconst uint32_t length = item & 15;\n-\tconst uint32_t id = item >> 4;\n+\tuint32_t length = item & 15;\n+\tif (item >= 0x8000) {\n+\t\tuint16_t tail;\n+\t\tmemcpy(&tail, at + 2, sizeof(tail));\n+\t\tlength += x86_scan32.address_length[tail & 2047];\n+\t}\n+\tconst uint32_t id = item >> 4 & 2047;\n \treturn X86_FUNCTION(commit_scan)(handle, code, size, address, insn,\n \t\t\t\t\t at, left, id, length, true);\n retry: {\n"},"hcboth198":{"tree":"140798f846303b2d4f8e77f456d021b3d1dd9d97","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex cef9a0a1..ffe76679 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1783,12 +1783,27 @@ X86_DEFINE_DECODERS(WideText, X86_TEXT)\n #endif\n #ifdef X86_MASKED\n #if !X86_WIDE\n-X86_MASKED X86_DEFINE_NEXT(Resolved, X86_ID, ID, true, false)\n X86_MASKED WORD_OUTLINE bool\n X86_FUNCTION(nextComplex)(csh ud, const uint8_t **code, size_t *size,\n                           uint64_t *address, cs_insn *insn)\n {\n-\treturn X86_FUNCTION(nextResolved)(ud, code, size, address, insn);\n+\tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n+\tconst size_t left = *size;\n+\tif (handle->disasm != X86_getInstruction ||\n+\t    handle->insn_id != X86_get_insn_id)\n+\t\treturn X86_disasmIterOrdinary(ud, code, size, address, insn);\n+\tif (!left)\n+\t\treturn false;\n+\tconst uint8_t *at = *code;\n+\tif (left < X86_READ_AHEAD ||\n+\t    (X86_FUNCTION(shared_cursors)(insn, size, address) &&\n+\t     (at[0] & 0xfe) == 0xf6))\n+\t\treturn X86_FUNCTION(rareID)(ud, code, size, address, insn);\n+\tuint32_t id = 0;\n+\tconst uint32_t length = X86_FUNCTION(scan_window)(at, &id);\n+\tif (!id)\n+\t\treturn X86_FUNCTION(rareID)(ud, code, size, address, insn);\n+\treturn X86_FUNCTION(commit_scan)(handle, code, size, address, insn, at, left, id, length, true);\n }\n \n X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n"},"hxguard211":{"tree":"668d010484f68bf0aa3c8c148951b3e1c8c99089","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex ffe76679..b11589ed 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1228,6 +1228,16 @@ X86_FUNCTION(scan_rex)(unsigned first)\n }\n #endif\n \n+#if !X86_WIDE && (defined(X86_MASKED) || \\\n+\t\t  (defined(WORD_NEON) && !defined(X86_SVE_SCAN)))\n+WORD_INLINE uint32_t X86_FUNCTION(first_pair)(const uint8_t *code)\n+{\n+\tuint16_t key;\n+\tmemcpy(&key, code, sizeof(key));\n+\treturn x86_scan32.extent[key];\n+}\n+#endif\n+\n /* The caller initializes *result to zero. Only a nonzero ID commits\n  * the length; early prefix failures and rejected plans leave a miss. */\n WORD_INLINE uint32_t X86_FUNCTION(scan)(const uint8_t *code, uint32_t *result,\n@@ -1238,9 +1248,7 @@ WORD_INLINE uint32_t X86_FUNCTION(scan)(const uint8_t *code, uint32_t *result,\n \t\t  (defined(WORD_NEON) && !defined(X86_SVE_SCAN)))\n \t/* An ordinary i386 hit has a final length and ID. A SIB whose\n \t * base can still change the length is a miss, not a short hit. */\n-\tuint16_t key;\n-\tmemcpy(&key, code, sizeof(key));\n-\tconst uint32_t item = x86_scan32.extent[key];\n+\tconst uint32_t item = X86_FUNCTION(first_pair)(code);\n \tif (WORD_LIKELY(item)) {\n \t\tif (WORD_LIKELY(item < 0x8000)) {\n \t\t\t*result = item >> 4;\n@@ -1642,8 +1650,9 @@ WORD_INLINE bool X86_FUNCTION(shared_output)(const cs_insn *insn,\n \t       (uintptr_t)ip - (uintptr_t)insn->detail < sizeof(cs_detail);\n }\n \n-#define X86_DEFINE_NEXT(name, output, fallback, masked, split_map) \\\n-\tWORD_INLINE bool X86_FUNCTION( \\\n+#define X86_DEFINE_NEXT(...) X86_DEFINE_READER(WORD_INLINE, __VA_ARGS__)\n+#define X86_DEFINE_READER(storage, name, output, fallback, masked, split_map) \\\n+\tstorage bool X86_FUNCTION( \\\n \t\tnext##name)(csh ud, const uint8_t **code, size_t *size, \\\n \t\t\t    uint64_t *address, cs_insn *insn) \\\n \t{ \\\n@@ -1783,59 +1792,30 @@ X86_DEFINE_DECODERS(WideText, X86_TEXT)\n #endif\n #ifdef X86_MASKED\n #if !X86_WIDE\n-X86_MASKED WORD_OUTLINE bool\n-X86_FUNCTION(nextComplex)(csh ud, const uint8_t **code, size_t *size,\n-                          uint64_t *address, cs_insn *insn)\n-{\n-\tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n-\tconst size_t left = *size;\n-\tif (handle->disasm != X86_getInstruction ||\n-\t    handle->insn_id != X86_get_insn_id)\n-\t\treturn X86_disasmIterOrdinary(ud, code, size, address, insn);\n-\tif (!left)\n-\t\treturn false;\n-\tconst uint8_t *at = *code;\n-\tif (left < X86_READ_AHEAD ||\n-\t    (X86_FUNCTION(shared_cursors)(insn, size, address) &&\n-\t     (at[0] & 0xfe) == 0xf6))\n-\t\treturn X86_FUNCTION(rareID)(ud, code, size, address, insn);\n-\tuint32_t id = 0;\n-\tconst uint32_t length = X86_FUNCTION(scan_window)(at, &id);\n-\tif (!id)\n-\t\treturn X86_FUNCTION(rareID)(ud, code, size, address, insn);\n-\treturn X86_FUNCTION(commit_scan)(handle, code, size, address, insn, at, left, id, length, true);\n-}\n+X86_MASKED X86_DEFINE_READER(WORD_OUTLINE, Complex, X86_ID, ID, true, false)\n \n+/* A final i386 pair needs neither the prefix scanner's state nor\n+ * its spill frame. Callback, short-input and shared-cursor cases\n+ * still enter the complete checked reader before any output. */\n X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n-                                                 size_t *size, uint64_t *address,\n-                                                 cs_insn *insn)\n+\t\t\t\t\t\tsize_t *size, uint64_t *address,\n+\t\t\t\t\t\tcs_insn *insn)\n {\n \tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n \tconst size_t left = *size;\n-\tif (left < X86_READ_AHEAD)\n-\t\tgoto retry;\n-\tif (handle->disasm != X86_getInstruction ||\n-\t    handle->insn_id != X86_get_insn_id ||\n-\t    X86_FUNCTION(shared_cursors)(insn, size, address))\n-\t\tgoto retry;\n-\tconst uint8_t *at = *code;\n-\tuint16_t key;\n-\tmemcpy(&key, at, sizeof(key));\n-\tconst uint32_t item = x86_scan32.extent[key];\n-\tif (!item || item >= 0xfc00)\n-\t\tgoto retry;\n-\tuint32_t length = item & 15;\n-\tif (item >= 0x8000) {\n-\t\tuint16_t tail;\n-\t\tmemcpy(&tail, at + 2, sizeof(tail));\n-\t\tlength += x86_scan32.address_length[tail & 2047];\n-\t}\n-\tconst uint32_t id = item >> 4 & 2047;\n-\treturn X86_FUNCTION(commit_scan)(handle, code, size, address, insn,\n-\t\t\t\t\t at, left, id, length, true);\n-retry: {\n-\t__attribute__((musttail)) return X86_FUNCTION(nextComplex)(ud, code, size, address, insn);\n+\tif (left >= X86_READ_AHEAD && handle->disasm == X86_getInstruction &&\n+\t    handle->insn_id == X86_get_insn_id &&\n+\t    !X86_FUNCTION(shared_cursors)(insn, size, address)) {\n+\t\tconst uint8_t *at = *code;\n+\t\tconst uint32_t item = X86_FUNCTION(first_pair)(at);\n+\t\tif (item && item < 0x8000)\n+\t\t\treturn X86_FUNCTION(commit_scan)(handle, code, size,\n+\t\t\t\t\t\t\t address, insn, at,\n+\t\t\t\t\t\t\t left, item >> 4,\n+\t\t\t\t\t\t\t item & 15, true);\n \t}\n+\t__attribute__((musttail)) return X86_FUNCTION(\n+\t\tnextComplex)(ud, code, size, address, insn);\n }\n #else\n X86_MASKED X86_DEFINE_NEXT(Masked, X86_ID, ID, true, false)\n@@ -1859,6 +1839,7 @@ X86_SVE_SCAN X86_DEFINE_NEXT(PredText, X86_TEXT, Text, true, false)\n X86_SVE_SCAN X86_DEFINE_NEXT(PredDetail, X86_DETAIL, Detail, true, false)\n #endif\n #undef X86_DEFINE_NEXT\n+#undef X86_DEFINE_READER\n #undef X86_DEFINE_DECODERS\n \n static x86_word_iter X86_FUNCTION(select)(const cs_struct *handle)\n"},"hxhit211":{"tree":"e808b99e389895a6c6a084267bdc955d2b558a1a","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex b11589ed..ed12e808 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1803,9 +1803,10 @@ X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n {\n \tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n \tconst size_t left = *size;\n-\tif (left >= X86_READ_AHEAD && handle->disasm == X86_getInstruction &&\n+\tif (handle->disasm == X86_getInstruction &&\n \t    handle->insn_id == X86_get_insn_id &&\n-\t    !X86_FUNCTION(shared_cursors)(insn, size, address)) {\n+\t    !X86_FUNCTION(shared_cursors)(insn, size, address) &&\n+\t    left >= X86_READ_AHEAD) {\n \t\tconst uint8_t *at = *code;\n \t\tconst uint32_t item = X86_FUNCTION(first_pair)(at);\n \t\tif (item && item < 0x8000)\n"},"hxfull211":{"tree":"d0577d20a0494898aee330f94ff564964407e3d3","paths":["arch/X86/X86WordDecode.h"],"patch":"diff --git a/arch/X86/X86WordDecode.h b/arch/X86/X86WordDecode.h\nindex ed12e808..187c9c34 100644\n--- a/arch/X86/X86WordDecode.h\n+++ b/arch/X86/X86WordDecode.h\n@@ -1803,17 +1803,24 @@ X86_MASKED static bool X86_FUNCTION(nextMasked)(csh ud, const uint8_t **code,\n {\n \tcs_struct *handle = (cs_struct *)(uintptr_t)ud;\n \tconst size_t left = *size;\n-\tif (handle->disasm == X86_getInstruction &&\n+\tif (left >= X86_READ_AHEAD && handle->disasm == X86_getInstruction &&\n \t    handle->insn_id == X86_get_insn_id &&\n-\t    !X86_FUNCTION(shared_cursors)(insn, size, address) &&\n-\t    left >= X86_READ_AHEAD) {\n+\t    !X86_FUNCTION(shared_cursors)(insn, size, address)) {\n \t\tconst uint8_t *at = *code;\n \t\tconst uint32_t item = X86_FUNCTION(first_pair)(at);\n-\t\tif (item && item < 0x8000)\n+\t\tif (item && item < 0xfc00) {\n+\t\t\tuint32_t length = item & 15;\n+\t\t\tif (item >= 0x8000) {\n+\t\t\t\tuint16_t tail;\n+\t\t\t\tmemcpy(&tail, at + 2, sizeof(tail));\n+\t\t\t\tlength +=\n+\t\t\t\t\tx86_scan32.address_length[tail & 2047];\n+\t\t\t}\n \t\t\treturn X86_FUNCTION(commit_scan)(handle, code, size,\n \t\t\t\t\t\t\t address, insn, at,\n-\t\t\t\t\t\t\t left, item >> 4,\n-\t\t\t\t\t\t\t item & 15, true);\n+\t\t\t\t\t\t\t left, item >> 4 & 2047,\n+\t\t\t\t\t\t\t length, true);\n+\t\t}\n \t}\n \t__attribute__((musttail)) return X86_FUNCTION(\n \t\tnextComplex)(ud, code, size, address, insn);\n"}}}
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
import subprocess
def digest(name, args):
    with subprocess.Popen(["build/tools-" + name + "/decoder-snapshot", *args], stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE) as proc:
        h = hashlib.sha256()
        total = 0
        for chunk in iter(lambda: proc.stdout.read(262144), b""):
            h.update(chunk)
            total += len(chunk)
        counts = json.loads(proc.stderr.read())
        assert proc.wait() == 0 and total > 0
        return [counts, total, h.hexdigest()]


def snaps(d):
 res=[]
 for case in json.loads((out/'corpus.json').read_text()):
  if case['bits']==16:continue
  assert case['bits']==spec['bits'][case['name']]
  for text,detail in [('0','0'),('1','1')]:
   args=[str(case['bits']),'0',text,detail,'0',str(out / case['path'])]
   res.append([args,digest(d.name[6:],args)])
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
(out/'stock32.json').write_text(json.dumps(reference))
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
 assert git('write-tree')==base and not git('diff','--name-only')
 git('apply','--index','--whitespace=error','-',input=v['patch'])
 assert git('write-tree')==v['tree'] and not git('diff','--name-only')
 assert git('diff','--cached','--name-only',base).splitlines()==v['paths']
 base=v['tree']
 log=run('ninja','-C',build,'-j2','capstone_static',text=True)
 assert 'X86WordDecoder.c.o'in log and 'libcapstone.a'in log
 assert not any('Building 'in line and not any(p in line for p in ('X86WordDecoder.c.o','X86PublicPackedIterator.c.o','X86PE32VectorScan.c.o','X86BatchScan.c.o','X86BatchScan32.c.o')) for line in log.splitlines()),log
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
  row=json.loads(sp.check_output([str(target),'capstone',mode,str(spec['bits'][sample]),str(reps),str(path)]))
 finally:target.unlink()
 assert row['library']=='capstone'and row['mode']==mode and row['bits']==spec['bits'][sample] and row['repeats']==reps and row['bytes']==path.stat().st_size
 assert min(row['cpu_ns'],row['wall_ns'])>0
 return row
def timed(r,reps,order):
 data={k:call(k,r,reps) for k in order}
 for row in data.values():
  assert all(row[a]==data['next'][a]for a in ['instructions','rejected','boundary_hash','value_hash'])
 return data
for sample,expected in spec['samples'].items():
 if spec['bits'][sample]!=32 and sample not in ('putty-amd64','scalar64'):continue
 path=Path('samples')/(sample+'.text')
 assert hashlib.sha256(path.read_bytes()).hexdigest()==expected
 for mode in ['scan']:
  scale=85000000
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
test "$(wc -l < evidence/consumers.jsonl)" = 7
