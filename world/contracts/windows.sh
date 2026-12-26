#!/bin/bash
set -euo pipefail
mkdir -p evidence
rev=4bf1152acfbfd4263415e3ad4a51ee6df59a1c23
git init -q capstone
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$rev"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$rev"
git -C capstone fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312" "eb35f92bf3a88b4b39822498f193141e7de37375"
test "$(git -C capstone rev-parse 'HEAD^{tree}')" = "8b14bfb69ba34d273b0434f47f622fe2ec31510e"
test "$(git -C capstone rev-parse 'eb35f92bf3a88b4b39822498f193141e7de37375^{tree}')" = "b09dfd6f964d243dcf86837c6c336dfbde1b8daf"
git -C capstone diff --binary "8346b0ec5d49dae36a66a83fd1971689a1481312" "eb35f92bf3a88b4b39822498f193141e7de37375" | git -C capstone apply --index
test "$(git -C capstone write-tree)" = "18ecad11925d536de38a7d04d50c369447a827f5"
echo "eb35f92bf3a88b4b39822498f193141e7de37375" >evidence/flag.txt
{ git -C capstone rev-parse HEAD; git -C capstone write-tree; } >evidence/revision.txt
cmake -G Ninja -S contracts -B mixed -DCMAKE_BUILD_TYPE=Release \
  -DCAPSTONE_SOURCE="$(cygpath -m "$PWD/capstone")" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
cmake --build mixed --parallel 4
ctest --test-dir mixed --output-on-failure --no-tests=error --parallel 2 --output-junit "$PWD/evidence/mixed.xml"
