#!/bin/sh
# usage: build_gen.sh CAPSTONE_SOURCE
# Build the reference library without the compiled decoders, and the generator
# with the same definitions.
set -e
cd "$(dirname "$0")/.."
src=$1
tools/build_capstone.sh "$src" build/ref -DCMAKE_C_FLAGS="-DCAPSTONE_NO_WORD_TEMPLATES" >/dev/null
DEF="-DCAPSTONE_NO_WORD_TEMPLATES -DCAPSTONE_USE_SYS_DYN_MEM -DCAPSTONE_HAS_XTENSA -DCAPSTONE_HAS_X86 -DCAPSTONE_HAS_SPARC -DCAPSTONE_HAS_RISCV -DCAPSTONE_HAS_POWERPC -DCAPSTONE_HAS_MIPS -DCAPSTONE_HAS_ARM -DCAPSTONE_HAS_AARCH64"
rm -f build/word_templates
c++ -std=c++17 -O2 -g1 -Wall -Wno-c99-extensions -Wno-unused-function $DEF -I"$src" -I"$src/include" "$src/suite/synctools/word_templates.cpp" build/ref/libcapstone.a -o build/word_templates
