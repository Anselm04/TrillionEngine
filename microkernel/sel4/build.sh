#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
SEL4_ROOT="$ROOT/microkernel/sel4"
LOCK="$SEL4_ROOT/manifest.lock"
OUT="${1:-$ROOT/build/trillion-sel4}"
WORKSPACE="$OUT/workspace"
BUILD="$WORKSPACE/build"

# shellcheck disable=SC1090
source "$LOCK"

for tool in git repo cmake ninja qemu-system-x86_64; do
    command -v "$tool" >/dev/null 2>&1 || {
        printf 'Missing required tool: %s\n' "$tool" >&2
        exit 1
    }
done

rm -rf "$WORKSPACE"
mkdir -p "$WORKSPACE"
cd "$WORKSPACE"

repo init \
    -u https://github.com/seL4/sel4test-manifest.git \
    -b "refs/tags/$SEL4_RELEASE" \
    --depth=1

manifest_commit="$(git -C .repo/manifests rev-parse HEAD)"
test "$manifest_commit" = "$SEL4TEST_MANIFEST_COMMIT"

repo sync -c --no-tags --no-clone-bundle

VENV="$OUT/venv"
rm -rf "$VENV"
python3 -m venv "$VENV"
"$VENV/bin/python" -m pip install --disable-pip-version-check "$WORKSPACE/kernel/tools/python-deps"
export PATH="$VENV/bin:$PATH"

actual_kernel="$(git -C kernel rev-parse HEAD)"
actual_tools="$(git -C tools/seL4 rev-parse HEAD)"
actual_runtime="$(git -C projects/sel4runtime rev-parse HEAD)"
actual_musl="$(git -C projects/musllibc rev-parse HEAD)"

test "$actual_kernel" = "$SEL4_KERNEL_COMMIT"
test "$actual_tools" = "$SEL4_TOOLS_COMMIT"
test "$actual_runtime" = "$SEL4_RUNTIME_COMMIT"
test "$actual_musl" = "$MUSLLIBC_COMMIT"

cp "$SEL4_ROOT/project/CMakeLists.txt" "$WORKSPACE/CMakeLists.txt"
cp "$SEL4_ROOT/project/settings.cmake" "$WORKSPACE/settings.cmake"
rm -rf "$WORKSPACE/trillion"
cp -R "$SEL4_ROOT/project/trillion" "$WORKSPACE/trillion"

mkdir -p "$BUILD"
cd "$BUILD"
../init-build.sh
ninja

printf 'TRILLION_SEL4_BUILD_OK\n'
