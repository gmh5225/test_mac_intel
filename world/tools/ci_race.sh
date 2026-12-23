#!/bin/bash
# Build Capstone at CAPSTONE_REFS (name=commit ...) and the pinned rivals with
# Clang 18, then race them on this host.
set -e
mkdir -p evidence build samples
{ lscpu; clang-18 --version; rustc --version; uname -a; } > evidence/host.txt
export CC=clang-18 CXX=clang++-18
bash tools/get_rivals.sh rivals 2>&1 | tee evidence/rivals.txt
clients=""
for ref in $CAPSTONE_REFS; do
  name=${ref%%=*}; commit=${ref#*=}
  git init -q capstone-$name
  git -C capstone-$name fetch -q --depth 1 https://github.com/NeverSight/capstone.git $commit
  git -C capstone-$name checkout -q FETCH_HEAD
  git -C capstone-$name rev-parse HEAD | sed "s|^|capstone-$name |" >> evidence/rivals.txt
  cmake -S bench -B build/$name -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAPSTONE_SOURCE=$PWD/capstone-$name -DRIVALS=$PWD/rivals >build/$name.log 2>&1 || { tail -40 build/$name.log; exit 1; }
  cmake --build build/$name --target world >>build/$name.log 2>&1 || { tail -60 build/$name.log; exit 1; }
  cp build/$name/world build/world-$name
  clients="$clients${clients:+,}$name=build/world-$name"
done
sha256sum build/world-* >> evidence/rivals.txt
arch=$(uname -m)
python3 -I tools/fetch_samples.py samples amd64 i386 arm64 armhf armel | tee evidence/samples.txt
curl -fsSL --retry 5 -o xul.dll https://raw.githubusercontent.com/athre0z/disas-bench/5e4265d719/input/xul.dll
python3 - <<'PY'
b = open('xul.dll', 'rb').read()[0x400:0x400 + 0x2460400]
open('samples/xul-x64.text', 'wb').write(b)
PY
rm xul.dll
race() { # arch rivals files rounds
  caps=""; for c in ${clients//,/ }; do caps="$caps${caps:+,}${c%%=*}:capstone"; done
  first=${clients%%=*}
  rest=""; for r in ${2//,/ }; do rest="$rest,$first:$r"; done
  taskset -c 0 python3 -I tools/race.py --world "$clients" --arch $1 --libs "$caps$rest" --files "$3" --rounds $4 --json "evidence/$1-$5.json" | tee -a evidence/table.txt
}
race x64 iced,yaxpeax,fadec,zydis,xed,bddisasm,distorm samples/xul-x64.text 3 xul
race x64 iced,yaxpeax,fadec,zydis,xed,bddisasm,distorm samples/amd64-bash.text,samples/amd64-crypto.text,samples/amd64-avcodec.text 5 linux
race x32 iced,yaxpeax,fadec,zydis,xed,bddisasm,distorm samples/i386-bash.text,samples/i386-avcodec.text 5 linux
race a64 exarmo,disarm,yaxpeax samples/arm64-bash.text,samples/arm64-crypto.text,samples/arm64-avcodec.text 5 linux
race t32 exarmo samples/armhf-bash.text,samples/armhf-avcodec.text 5 linux
race a32 exarmo samples/armel-bash.text,samples/armel-avcodec.text 5 linux
