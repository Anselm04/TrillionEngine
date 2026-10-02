#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=/dev/null
source "$ROOT/sel4/dependencies.lock"

WORKSPACE="${TRILLION_SEL4_WORKSPACE:-$ROOT/build/trillion-sel4-workspace}"
BUILD="${TRILLION_SEL4_BUILD:-$ROOT/build/trillion-sel4}"

checkout_exact() {
    local url="$1"
    local destination="$2"
    local revision="$3"

    rm -rf "$destination"
    mkdir -p "$destination"
    git -C "$destination" init -q
    git -C "$destination" remote add origin "$url"
    git -C "$destination" fetch -q --depth 1 origin "$revision"
    git -C "$destination" checkout -q --detach FETCH_HEAD

    local actual
    actual="$(git -C "$destination" rev-parse HEAD)"
    if [[ "$actual" != "$revision" ]]; then
        printf 'Dependency integrity failure for %s: expected %s, got %s\n'             "$url" "$revision" "$actual" >&2
        exit 1
    fi
}

rm -rf "$WORKSPACE" "$BUILD"
mkdir -p "$WORKSPACE/projects" "$WORKSPACE/tools"

checkout_exact "https://github.com/seL4/seL4.git"     "$WORKSPACE/kernel" "$SEL4_KERNEL_SHA"
checkout_exact "https://github.com/seL4/seL4_tools.git"     "$WORKSPACE/tools/seL4" "$SEL4_TOOLS_SHA"
checkout_exact "https://github.com/seL4/sel4runtime.git"     "$WORKSPACE/projects/sel4runtime" "$SEL4_RUNTIME_SHA"
checkout_exact "https://github.com/seL4/musllibc.git"     "$WORKSPACE/projects/musllibc" "$SEL4_MUSLLIBC_SHA"

ln -s "$ROOT/sel4/trillion" "$WORKSPACE/projects/trillion"
ln -s "$ROOT/sel4/settings.cmake" "$WORKSPACE/settings.cmake"
ln -s "$WORKSPACE/tools/seL4/cmake-tool/default-CMakeLists.txt"     "$WORKSPACE/CMakeLists.txt"

cmake -S "$WORKSPACE" -B "$BUILD" -G Ninja     -DCMAKE_TOOLCHAIN_FILE="$WORKSPACE/kernel/gcc.cmake"     -DPLATFORM=x86_64     -DSIMULATION=ON

ninja -C "$BUILD" rootserver_image simulate_gen

printf 'TRILLION_SEL4_BUILD_OK %s\n' "$BUILD"
