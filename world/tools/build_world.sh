#!/bin/sh
# usage: build_world.sh CAPSTONE_SOURCE CAPSTONE_LIBRARY OUTPUT
set -e
cd "$(dirname "$0")/.."
src=$1; lib=$2; out=$3
R=rivals; B=rivals/b
XED=""; XLIB=""
if [ -f $B/xed/kit/lib/libxed.a ]; then XED="-DHAVE_XED -I$B/xed/kit/include"; XLIB=$B/xed/kit/lib/libxed.a; fi
cc -O2 -DNDEBUG -DZYDIS_STATIC_BUILD -DZYCORE_STATIC_BUILD -DSUPPORT_64BIT_OFFSET $XED \
  -I$R/fadec -I$B/fadec/include -I$R/disarm -I$B/disarm -I$B/disarm/include \
  -I$R/zydis/include -I$R/zydis/dependencies/zycore/include -I$B/zydis -I$B/zydis/zycore \
  -I$R/bddisasm/inc -I$R/distorm/include -c bench/c_rivals.c -o "$out.c.o"
rm -f "$out"
c++ -std=c++17 -O2 -DNDEBUG -I"$src/include" -Ibench bench/world.cpp "$out.c.o" "$lib" \
  $B/fadec/libfadec.a $B/disarm/libdisarm64.a $B/zydis/libZydis.a $B/zydis/zycore/libZycore.a \
  $B/bddisasm/libbddisasm.a $B/distorm/libdistorm3.a $XLIB rivals/target/release/librivals.a \
  $([ "$(uname)" = Linux ] && echo "-lpthread -ldl -lm") -o "$out"
rm -f "$out.c.o"
