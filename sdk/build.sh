#!/usr/bin/env bash
set -euo pipefail
root=$PWD
ev=$root/evidence
cd nd
export CC=clang-18 CXX=clang++-18
export CMAKE_BUILD_PARALLEL_LEVEL=4
ulimit -c 0
clang --version
"$CC" --version
df -h .
cmake -S . -B build-sdk -G Ninja -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release \
  -DNEVERD_BUILD_SHARED=ON -DNEVERD_BUILD_GUI=OFF -DNEVERD_ENABLE_CPU_EMULATION=OFF \
  -DNEVERD_ENABLE_DRIVER_EMULATION=OFF -DNEVERD_ENABLE_SEMANTIC_TESTS=ON \
  -DNEVERD_ENABLE_Z3=OFF -DNEVERD_ENABLE_WEB_ANALYSIS=ON -DICU_ROOT="$RUNNER_TEMP/sdk-icu/install" \
  -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld -DCMAKE_SHARED_LINKER_FLAGS=-fuse-ld=lld \
  -DPython3_EXECUTABLE="$(command -v python3)" 2>&1 | tee "$ev/configure.log"
verify(){
  grep -F "$RUNNER_TEMP/sdk-icu/install/lib/libicuuc.so" build-sdk/CMakeCache.txt
  grep -F 'Web Brotli: using native static SDK 1.2.0' "$ev/configure.log"
  if grep -q "ASAR unavailable" "$ev/configure.log"; then exit 1; fi
  grep -qm1 'DNEVERD_WEB_ICU=1' build-sdk/build.ninja
  grep -qm1 'DNEVERD_WEB_BROTLI=1' build-sdk/build.ninja
  grep -Fx "LLVM_SOURCE_DIR:STATIC=$PWD/third_party/llvm-project/llvm" build-sdk/CMakeCache.txt
  grep -Fx 'NEVERD_LLVM_PREBUILT:INTERNAL=OFF' build-sdk/CMakeCache.txt
  grep -Fx 'CAPSTONE_X86_WORD_TEMPLATES:BOOL=ON' build-sdk/CMakeCache.txt
  grep -Fx 'CAPSTONE_MIXED_NATIVE_OPERANDS:BOOL=ON' build-sdk/CMakeCache.txt
  test "$(git -C third_party/capstone write-tree)" = "$(cat "$ev/tree.txt")"
  git -C third_party/capstone diff --exit-code
  test -z "$(git -C third_party/llvm-project status --porcelain)"
  test "$(git -C third_party/llvm-project rev-parse HEAD)" = 31d053f5feed4b463cd70fb0b8bc5508829caaaf
  test "$(git write-tree)" = "$(cat "$ev/neverd.txt")"
  git diff --exit-code -- docs/architecture.md lib/backend/c/pass/LLVMC/LLVMCDeadStoreAnalysis.cpp lib/backend/llvm/resolve/MedLLVMAddrResolve.cpp unittests/BinaryDiffSDKTests.cpp unittests/lift/core/LLVMCFrameMemoryTests.cpp unittests/lift/format/MachOPointerRelocationBoundaryTests.cpp
}
verify
mapfile -t targets < "$root/sdk/targets.txt"
test "${#targets[@]}" = 22
export NINJA_STATUS='[%f/%t %es] '
set +e
python3 scripts/build.py build-sdk --config Release --target neverd "${targets[@]}" NeverDSemanticTests NeverDMachOPointerRelocationBoundaryTests NeverDLLVMCFrameMemoryTests NeverDJumpTableTests --parallel 4 -- -k 5 2>&1 | tee "$ev/build.log" | awk 'NR%100==1 || /FAILED:|error:|^ninja:|^Traceback/ {print substr($0,1,240); fflush()}'
rc=$?
set -e
df -h .
cp build-sdk/neverd-build-receipt.json "$ev/receipt.json"
if ((rc));then
  tail -42 "$ev/build.log" |cut -c1-220
  exit "$rc"
fi
verify
python3 - "$ev/receipt.json" <<'PY'
import sys,json,hashlib,pathlib
p=pathlib.Path('build-sdk')
r=json.load(open(sys.argv[1]))
assert r['status']=='success' and r['configuration']=='Release'
for key,file in [('snapshot','.neverd-deps/snapshot.json'),('inputs','neverd-dependency-inputs.json'),('cache','CMakeCache.txt')]:
    assert hashlib.sha256((p/file).read_bytes()).hexdigest()==r[key+'_sha256']
print('Release receipt checked')
PY
sha256sum build-sdk/bin/NeverD{BinaryDiffSDK,Semantic}Tests build-sdk/bin/libneverd.so build-sdk/third_party/capstone/libcapstone.a | tee "$ev/libraries.txt"
git status --porcelain >"$ev/post.txt"
