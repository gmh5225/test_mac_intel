#!/bin/sh
# usage: build_capstone.sh SOURCE BUILD_DIR [extra cmake args]
# Same architectures and optimization flags as NeverD's product build.
set -e
src=$1; out=$2; shift 2
cmake -S "$src" -B "$out" -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCAPSTONE_BUILD_SHARED_LIBS=OFF -DCAPSTONE_BUILD_STATIC_LIBS=ON \
  -DCAPSTONE_BUILD_CSTOOL=OFF -DCAPSTONE_BUILD_LEGACY_TESTS=OFF -DCAPSTONE_BUILD_CSTEST=OFF \
  -DCAPSTONE_ARCHITECTURE_DEFAULT=OFF -DCAPSTONE_X86_SUPPORT=ON -DCAPSTONE_ARM_SUPPORT=ON \
  -DCAPSTONE_AARCH64_SUPPORT=ON -DCAPSTONE_RISCV_SUPPORT=ON -DCAPSTONE_PPC_SUPPORT=ON \
  -DCAPSTONE_SPARC_SUPPORT=ON -DCAPSTONE_XTENSA_SUPPORT=ON -DCAPSTONE_MIPS_SUPPORT=ON \
  -DCMAKE_C_FLAGS_RELEASE="-O3 -DNDEBUG -fomit-frame-pointer" "$@" >"$out.configure.log" 2>&1 || { tail -30 "$out.configure.log"; exit 1; }
cmake --build "$out" --parallel 6 >"$out.build.log" 2>&1 || { tail -30 "$out.build.log"; exit 1; }
ls -la "$out"/libcapstone*.a
