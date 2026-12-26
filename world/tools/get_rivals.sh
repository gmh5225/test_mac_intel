#!/bin/sh
# Check out and build every rival decoder at the pinned revision.
# usage: get_rivals.sh DIRECTORY
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$1/b"; cd "$1"; R=$PWD
get() { # name url revision
  [ -e "$1" ] || { git init -q "$1" && git -C "$1" fetch -q --depth 1 "$2" "$3" && git -C "$1" checkout -q FETCH_HEAD; }
  git -C "$1" rev-parse HEAD | sed "s|^|$1 |"
}
get exarmo https://github.com/Vector35/exarmo.git c76dafa0cc3ef7043870f5a16cf037f8982f5796
get disarm https://github.com/aengelke/disarm.git 8770f6d6f0c62e7e008f4bf0e04d22197ecb98e3
get fadec https://github.com/aengelke/fadec.git c9f78f532b9004de278489019ab2c6c28ae9746e
get bddisasm https://github.com/bitdefender/bddisasm.git 55579155631af30d53a88d89556ecd6ea9f616a5
get distorm https://github.com/gdabah/distorm.git 7a02caa1a936f0a653fc75f1aaea9bd3fa654603
get zydis https://github.com/zyantific/zydis.git 4dccded0896c210b605fad30e14548870aa27ff3
git -C zydis submodule update -q --init --depth 1
get yaxpeax-x86 https://github.com/iximeow/yaxpeax-x86.git 2d5ee5aac4c724cda308003f8103b15fe6ab2be7
get yaxpeax-arm https://github.com/iximeow/yaxpeax-arm.git 16696f064b97bbb405c381b548519d41ca2bf117
get iced https://github.com/NeverSight/iced.git 8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31
get xed https://github.com/intelxed/xed.git 0bcb6237345c5066726dcc08b3d87928df3b5b26
get mbuild https://github.com/intelxed/mbuild.git 1b437e409221a2b5703b4d8896baa20d43e4ba1a
"$here/tools/build_c_rivals.sh"
mkdir -p b/xed && (cd b/xed && python3 ../../xed/mfile.py --opt=3 --no-encoder --build-dir="$PWD/obj" --install-dir="$PWD/kit" install >xed.log 2>&1 || { tail -20 xed.log; exit 1; }; rm -rf obj)
CARGO_TARGET_DIR="$R/target" cargo build --release --manifest-path "$here/bench/rs/Cargo.toml" >cargo.log 2>&1 || { tail -40 cargo.log; exit 1; }
ls -la target/release/librivals.a b/xed/kit/lib/libxed.a
