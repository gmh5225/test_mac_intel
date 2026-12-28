#!/bin/bash
set -euo pipefail
mkdir -p evidence
rev=5a475d4601b93243f11d50eb6eec5d8d03f4416d
git init -q capstone
git -C capstone config core.autocrlf false
git -C capstone fetch -q --depth 1 https://github.com/NeverSight/capstone.git "$rev"
git -C capstone checkout -q FETCH_HEAD
test "$(git -C capstone rev-parse HEAD)" = "$rev"
git -C capstone fetch -q --depth=1 https://github.com/NeverSight/capstone.git "8346b0ec5d49dae36a66a83fd1971689a1481312" "96db04d72b58aa431e65cd82b62c1b3b8b22ab61"
test "$(git -C capstone rev-parse 'HEAD^{tree}')" = "7255ddd0f6419a05b5323f8f5061097ed1a0faf3"
test "$(git -C capstone rev-parse '96db04d72b58aa431e65cd82b62c1b3b8b22ab61^{tree}')" = "9e5cd6eae4192b58855bd18ffd339951cde41667"
git -C capstone diff --binary "8346b0ec5d49dae36a66a83fd1971689a1481312" "96db04d72b58aa431e65cd82b62c1b3b8b22ab61" | git -C capstone apply --index
test "$(git -C capstone write-tree)" = "cb2e0a0339eb5ecdcf118efb1f507817494f2465"
echo "96db04d72b58aa431e65cd82b62c1b3b8b22ab61" >evidence/flag.txt
python -I -c 'import json,sys;sys.stdout.buffer.write(json.load(open("contracts/delta.json")).encode("utf-8"))' |git -C capstone apply --index --whitespace=error -
test "$(git -C capstone write-tree)" = "47b5769a6ff24ec61c5f96e7bbfc7c198de40f8b"
git -C capstone diff --cached --check
for util in riscv_gpr_print riscv_mapping_counts; do
  python -I "capstone/suite/synctools/$util.py" --check
done
{ git -C capstone rev-parse HEAD; git -C capstone write-tree; } >evidence/revision.txt
cmake -G Ninja -S contracts -B mixed -DCMAKE_BUILD_TYPE=Release \
  -DCAPSTONE_SOURCE="$(cygpath -m "$PWD/capstone")" -DCAPSTONE_X86_WORD_TEMPLATES=ON -DCAPSTONE_MIXED_NATIVE_OPERANDS=ON
cmake --build mixed --parallel 4
ctest --test-dir mixed --output-on-failure --no-tests=error --parallel 2 --output-junit "$PWD/evidence/mixed.xml"
