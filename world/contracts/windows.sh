#!/bin/bash
set -euo pipefail
mkdir -p evidence
rev=54c5b20aea8b641009746a1a28d0d8478c6a3d4b
git init -q capstone
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$rev"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$rev"
git -C capstone rev-parse HEAD HEAD^{tree} >evidence/revision.txt
cmake -G Ninja -S contracts -B mixed -DCMAKE_BUILD_TYPE=Release \
  -DCAPSTONE_SOURCE="$(cygpath -m "$PWD/capstone")" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
cmake --build mixed --parallel 4
ctest --test-dir mixed --output-on-failure --no-tests=error --parallel 2 --output-junit "$PWD/evidence/mixed.xml"
