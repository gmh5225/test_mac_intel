#!/bin/bash
set -euo pipefail
mkdir -p evidence
rev=2ac39787776f627d31fa7c20b945d0824923b68d
git init -q capstone
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$rev"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$rev"
git -C capstone rev-parse HEAD HEAD^{tree} >evidence/revision.txt
cmake -G Ninja -S capstone -B core -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_ARCHITECTURE_DEFAULT=OFF \
 -DCAPSTONE_X86_SUPPORT=ON -DCAPSTONE_ARM_SUPPORT=ON -DCAPSTONE_AARCH64_SUPPORT=ON \
 -DCAPSTONE_BUILD_CSTEST=ON -DCAPSTONE_BUILD_CSTOOL=OFF -DCAPSTONE_BUILD_LEGACY_TESTS=OFF
cmake --build core --parallel 4 --target x86_simple_output x86_scan_batch sstream
ctest --test-dir core --output-on-failure --no-tests=error -R '^unit_(x86_simple_output|x86_scan_batch|sstream)$' --output-junit "$PWD/evidence/core.xml"
cmake -G Ninja -S contracts -B mixed -DCMAKE_BUILD_TYPE=Release \
  -DCAPSTONE_SOURCE="$(cygpath -m "$PWD/capstone")" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
cmake --build mixed --parallel 4
ctest --test-dir mixed --output-on-failure --no-tests=error --parallel 2 --output-junit "$PWD/evidence/mixed.xml"
