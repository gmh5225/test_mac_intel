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
sudo apt-get -o Acquire::Retries=3 -qq install -y clang-18 clang-23 libclang-rt-23-dev lld-23 llvm-23 ninja-build cmake gcc-multilib libc6-dev-arm64-cross libgcc-13-dev-arm64-cross python3-dev >"$RUNNER_TEMP/sdk-apt.log"
echo /usr/lib/llvm-23/bin >>"$GITHUB_PATH"
dev=fa74c851e14fa071a6fdb6668a62b6fffef5d9b8
pin=3fffb760eaa9267648bd44efdceaeadb75b46ebf
llvm=31d053f5feed4b463cd70fb0b8bc5508829caaaf
candidate=09bbccfa2828bc2be36ab206d5ae70d2e40db2e4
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
test "$(git diff --cached --name-only)" = unittests/BinaryDiffSDKTests.cpp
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
