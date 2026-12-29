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
python3 -I rivals/records.py
taskset -c "$(python3 -I -c 'import os;print(min(os.sched_getaffinity(0)))')" python3 -I -u "$tool/measure.py" --baseline build/tools-next/decoder-compare --candidate build/tools-word/decoder-compare \
  --manifest evidence/corpus.json --metadata evidence/meta.json --out evidence/run --samples 20 --minimum-cpu-ms 100
