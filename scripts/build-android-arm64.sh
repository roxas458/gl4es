#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ndk="${ANDROID_NDK_HOME:-${ANDROID_NDK_ROOT:-}}"
if [[ ! -f "$ndk/build/cmake/android.toolchain.cmake" ]]; then
    echo "Set ANDROID_NDK_HOME to an installed Android NDK r28 or newer." >&2
    exit 1
fi
build="$root/build/android-arm64"
cmake -S "$root" -B "$build" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$ndk/build/cmake/android.toolchain.cmake" \
    -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-23 \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo -DSTATICLIB=OFF \
    -DUSE_ANDROID_LOG=ON -DNOX11=ON -DGBM=OFF -DEGL_WRAPPER=OFF
cmake --build "$build" --target GL
python3 "$root/tests/check_android_elf.py" "$root/lib/libGL.so"
mkdir -p "$build/artifacts/arm64-v8a"
cp "$root/lib/libGL.so" "$build/artifacts/arm64-v8a/"
