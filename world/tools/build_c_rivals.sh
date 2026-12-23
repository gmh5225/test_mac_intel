#!/bin/sh
# Release static libraries of the C rivals with their own build systems.
set -e
cd "$(dirname "$0")/../rivals"
R=$PWD
q() { "$@" >>"$R/build.log" 2>&1 || { tail -30 "$R/build.log"; exit 1; }; }
: >"$R/build.log"
q cmake -S fadec -B b/fadec -G Ninja -DCMAKE_BUILD_TYPE=Release -DFADEC_ARCHMODE=both -DFADEC_ENCODE2=OFF
q cmake --build b/fadec
q cmake -S disarm -B b/disarm -G Ninja -DCMAKE_BUILD_TYPE=Release
q cmake --build b/disarm
q cmake -S zydis -B b/zydis -G Ninja -DCMAKE_BUILD_TYPE=Release -DZYDIS_BUILD_TOOLS=OFF -DZYDIS_BUILD_EXAMPLES=OFF -DZYDIS_BUILD_TESTS=OFF
q cmake --build b/zydis
q cmake -S bddisasm -B b/bddisasm -G Ninja -DCMAKE_BUILD_TYPE=Release -DBDD_INCLUDE_TOOL=OFF -DBDD_INCLUDE_ISAGENERATOR_X86=OFF
q cmake --build b/bddisasm --target bddisasm
mkdir -p b/distorm
for f in distorm/src/*.c; do q cc -O3 -DNDEBUG -DSUPPORT_64BIT_OFFSET -Idistorm/include -c "$f" -o "b/distorm/$(basename "$f" .c).o"; done
rm -f b/distorm/libdistorm3.a
q ar rcs b/distorm/libdistorm3.a b/distorm/*.o
find b -name '*.a'
