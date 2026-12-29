#!/usr/bin/env bash
set -euo pipefail
mkdir -p evidence
root=$PWD
ev=$root/evidence
exec > >(tee "$ev/inputs.log") 2>&1
printf 'CI %s\n' "$GITHUB_SHA"
git rev-parse HEAD
df -h .
lscpu | grep -E '^Model name|^CPU\(s\)|^Architecture:'
# clang-18 builds the project. A recent standalone frontend is only used
# for compiling the cross-platform test fixtures and the emitted IR.
curl --fail --silent --show-error --retry 3 https://apt.llvm.org/llvm-snapshot.gpg.key -o "$RUNNER_TEMP/neverd-llvm.asc"
gpg --show-keys --with-colons "$RUNNER_TEMP/neverd-llvm.asc" | grep '^fpr:.*6084F3CF814B57C1CF12EFD515CF4D18AF4F7421:'
sudo install -m 0644 "$RUNNER_TEMP/neverd-llvm.asc" /usr/share/keyrings/neverd-llvm.asc
echo 'deb [signed-by=/usr/share/keyrings/neverd-llvm.asc] https://apt.llvm.org/noble/ llvm-toolchain-noble-23 main' | sudo tee /etc/apt/sources.list.d/neverd-llvm.list
sudo apt-get -o Acquire::Retries=3 -qq update
sudo apt-get -o Acquire::Retries=3 -qq install -y clang-18 clang-23 libclang-rt-23-dev lld-23 llvm-23 ninja-build cmake gcc-multilib libc6-dev-arm64-cross libgcc-13-dev-arm64-cross python3-dev pkg-config >"$RUNNER_TEMP/sdk-apt.log"
echo /usr/lib/llvm-23/bin >>"$GITHUB_PATH"
dev=68ce0d7f0a4ccb67957265567a45526d44a2cdef
pin=3fffb760eaa9267648bd44efdceaeadb75b46ebf
llvm=31d053f5feed4b463cd70fb0b8bc5508829caaaf
candidate=ed5a4720bfd9a70b0cb21d3ea08dd5815c73490a
git init -q nd
cd nd
git remote add origin https://github.com/NeverSight/NeverD.git
git fetch --depth 1 --no-tags origin "$dev"
git checkout --detach --quiet FETCH_HEAD
test "$(git rev-parse HEAD)" = "$dev"
test "$(git rev-parse HEAD:third_party/capstone)" = "$pin"
test "$(git rev-parse HEAD:third_party/llvm-project)" = "$llvm"
test "$(git hash-object unittests/BinaryDiffSDKTests.cpp)" = 16d1dc4c182fa13872189e702e78437aeaea427d
test "$(git ls-remote https://github.com/NeverSight/llvm-project.git refs/heads/main |cut -f1)" = "$llvm"
git config -f .gitmodules --get-regexp '^submodule\..*\.url$' | tee "$ev/urls.txt"
test "$(grep -c ' https://github.com/NeverSight/[A-Za-z0-9._-]*$' "$ev/urls.txt")" = 12
mapfile -t modules < <(git ls-tree -r HEAD | awk '$1=="160000" {print $4}')
test "${#modules[@]}" = 12
for m in "${modules[@]}"; do
  ref=$(git rev-parse "HEAD:$m")
  url=$(git config -f .gitmodules --get "submodule.$m.url")
  [[ $url =~ ^https://github\.com/NeverSight/[A-Za-z0-9._-]+$ ]]
  git init -q "$m"
  git -C "$m" remote add origin "$url"
  cmd=(git -C "$m" fetch --no-tags --depth=1)
  case "$m" in
    third_party/llvm-project|signatures|unittests/corpus)
      git -C "$m" config remote.origin.promisor true
      git -C "$m" config remote.origin.partialclonefilter blob:none
      cmd+=(--filter=blob:none)
      ;;
  esac
  "${cmd[@]}" origin "$ref"
  case "$m" in
    third_party/llvm-project)
      git -C "$m" sparse-checkout set --cone llvm cmake third-party
      ;;
    signatures)
      git -C "$m" sparse-checkout set --cone features/evidence features/profiles features/rules
      ;;
    unittests/corpus)
      git -C "$m" sparse-checkout set --no-cone '/corpus/windows-eh/msvc/x86/native/gs/o2/windows-seh-tests/xcpt4-msvc-x86-native-gs-o2.exe' '/corpus/windows-eh/msvc/x86/native/no-gs/o0/windows-seh-tests/xcpt4-msvc-x86-native-no-gs-o0.exe'
      ;;
  esac
  git -C "$m" checkout --detach --quiet "$ref"
  test "$(git -C "$m" rev-parse HEAD)" = "$ref"
  test -z "$(git -C "$m" status --porcelain)"
  printf '%s %s\n' "$m" "$ref"
done
git submodule init
test "$(find unittests/corpus/corpus -type f -name 'xcpt4-*.exe'|wc -l)" = 2
test -z "$(git status --porcelain --ignore-submodules=none)"
python3 -I -c 'import sys,json; sys.stdout.buffer.write(json.load(open(sys.argv[1])).encode())' "$root/sdk/observation.json" | git apply --index --whitespace=error -
test "$(git hash-object unittests/BinaryDiffSDKTests.cpp)" = 767786f444e0dd84f73494e1a6269118f9af2390
git diff --cached --check
test "$(git write-tree)" = 8a48840deda54ab78358a4f8fc7fade9c65efc46
test "$(git -C third_party/unicorn rev-parse HEAD)" = 10a2f505492250687ae6e3d39ff6567fc08a41d3
echo "8a48840deda54ab78358a4f8fc7fade9c65efc46" >"$ev/neverd.txt"
python3 -I -c 'import sys,json; sys.stdout.buffer.write(json.load(open(sys.argv[1])).encode())' "$root/world/contracts/delta.json" | git -C third_party/capstone apply --index --whitespace=error -
git -C third_party/capstone diff --cached --check
git -C third_party/capstone diff --exit-code
test "$(git -C third_party/capstone write-tree)" = "$candidate"
echo "$candidate" >"$ev/tree.txt"
test -f third_party/llvm-project/llvm/CMakeLists.txt
pkg=cef.redist.x64.120.2.7.nupkg
curl --fail --silent --show-error --retry 3 --location "https://api.nuget.org/v3-flatcontainer/cef.redist.x64/120.2.7/$pkg" -o "$RUNNER_TEMP/$pkg"
echo "e7f2e0b6860d8cce3ab66d7cb50492b9e1ea601172c850e5c7595d2a45baff17  $RUNNER_TEMP/$pkg" |sha256sum -c -
df -h .
# Mirror the exact source hash of scripts/build_web_icu.sh. Its default
# runConfigureICU system is macOS; this runner uses the Linux Clang target.
test "$(git hash-object scripts/build_web_icu.sh)" = 0bf70b99ac8caf4565492ec8dd7931355ff991de
icu="$RUNNER_TEMP/sdk-icu"
mkdir -p "$icu/build"
curl -fLsS --retry 3 --max-time 600 --proto '=https' --proto-redir '=https' -o "$icu/icu.tgz" \
  https://github.com/unicode-org/icu/releases/download/release-77-1/icu4c-77_1-src.tgz
echo "588e431f77327c39031ffbb8843c0e3bc122c211374485fa87dc5f3faff24061  $icu/icu.tgz" |sha256sum -c -
tar -xzf "$icu/icu.tgz" -C "$icu"
(
  cd "$icu/build"
  CC=clang-18 CXX=clang++-18 "$icu/icu/source/configure" --prefix="$icu/install" \
    --enable-shared --disable-static --enable-rpath --disable-samples --disable-tests
  make -j4
  make install
) >"$ev/icu.log" 2>&1 || { tail -60 "$ev/icu.log"; exit 1; }
test -s "$icu/install/lib/libicuuc.so.77.1"
test -s "$icu/install/lib/libicudata.so.77.1"
grep 'U_ICU_VERSION ' "$icu/install/include/unicode/uvernum.h"
echo "LD_LIBRARY_PATH=$icu/install/lib" >> "$GITHUB_ENV"
rm -rf -- "$icu/icu.tgz" "$icu/build" "$icu/icu"
# Enable the other optional archive consumers using the project manifest.
brotli="$RUNNER_TEMP/sdk-brotli"
mkdir -p "$brotli"
python3 -I - <<'PY'
import json
b=json.load(open('cmake/web-product-dependencies.json'))['brotli']
assert b['version']=='1.2.0' and b['sha256']=='816c96e8e8f193b40151dad7e8ff37b1221d019dbcb9c35cd3fadbfe6477dfec'
PY
curl -fLsS --retry 3 --max-time 600 --proto '=https' --proto-redir '=https' -o "$brotli/source.tgz" \
  https://github.com/google/brotli/archive/refs/tags/v1.2.0.tar.gz
echo "816c96e8e8f193b40151dad7e8ff37b1221d019dbcb9c35cd3fadbfe6477dfec  $brotli/source.tgz" |sha256sum -c -
tar -xzf "$brotli/source.tgz" -C "$brotli"
cmake -S "$brotli/brotli-1.2.0" -B "$brotli/build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_C_COMPILER=clang-18 -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DCMAKE_INSTALL_LIBDIR=lib \
 -DCMAKE_INSTALL_PREFIX="$brotli/install" -DBUILD_SHARED_LIBS=OFF -DBROTLI_BUILD_TOOLS=OFF -DBROTLI_DISABLE_TESTS=ON
cmake --build "$brotli/build" --parallel 4
cmake --install "$brotli/build"
test -f "$brotli/install/lib/libbrotlidec.a"
test -f "$brotli/install/lib/libbrotlicommon.a"
export PKG_CONFIG_PATH="$brotli/install/lib/pkgconfig"
pkg-config --print-errors --exact-version=1.2.0 libbrotlidec
echo "PKG_CONFIG_PATH=$PKG_CONFIG_PATH" >> "$GITHUB_ENV"
rm -rf -- "$brotli/source.tgz" "$brotli/brotli-1.2.0" "$brotli/build"
df -h .
