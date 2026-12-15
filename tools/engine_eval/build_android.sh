#!/usr/bin/env bash
# Cross-build the P00 headless harnesses and core shared libraries with the
# Android NDK, then report the ELF LOAD segment alignment of every .so
# (Google Play requires 16 KB = 0x4000 alignment for native libraries).
#
# Usage: tools/engine_eval/build_android.sh [abi ...]   (default: arm64-v8a x86_64)
# Env:   ANDROID_HOME (SDK), NDK_VERSION (default 28.2.13676358), MIN_SDK (default 26)
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SDK="${ANDROID_HOME:?ANDROID_HOME must point to the Android SDK}"
NDK_VERSION="${NDK_VERSION:-28.2.13676358}"
MIN_SDK="${MIN_SDK:-26}"
NDK="$SDK/ndk/$NDK_VERSION"
CMAKE_BIN="$SDK/cmake/3.22.1/bin"
ABIS=("$@")
[ ${#ABIS[@]} -eq 0 ] && ABIS=(arm64-v8a x86_64)

case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) HOST_TAG=windows-x86_64; EXE=.exe ;;
  Darwin) HOST_TAG=darwin-x86_64; EXE= ;;
  *) HOST_TAG=linux-x86_64; EXE= ;;
esac
READELF="$NDK/toolchains/llvm/prebuilt/$HOST_TAG/bin/llvm-readelf$EXE"

for abi in "${ABIS[@]}"; do
  build="$ROOT/build/engine_eval/android-$abi"
  "$CMAKE_BIN/cmake$EXE" -S "$ROOT/tools/engine_eval" -B "$build" -G Ninja \
    -DCMAKE_MAKE_PROGRAM="$CMAKE_BIN/ninja$EXE" \
    -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
    -DANDROID_ABI="$abi" -DANDROID_PLATFORM="android-$MIN_SDK" \
    -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=Release >"$build.configure.log" 2>&1 \
    || { tail -20 "$build.configure.log"; exit 1; }
  "$CMAKE_BIN/cmake$EXE" --build "$build" >"$build.build.log" 2>&1 \
    || { grep -E "error|FAILED" "$build.build.log" | head -20; exit 1; }
  echo "== $abi (NDK $NDK_VERSION, minSdk $MIN_SDK): LOAD segment alignment"
  for f in "$build"/libretro_*.so "$build"/headless_*; do
    aligns="$("$READELF" -lW "$f" | awk '$1=="LOAD"{print $NF}' | sort -u | tr '\n' ' ')"
    status=OK
    for a in $aligns; do
      [ $((a)) -lt 16384 ] && status="FAIL(<16KB)"
    done
    printf '  %-28s %-10s align=%s\n' "$(basename "$f")" "$status" "$aligns"
  done
done
