#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
SRC="$ROOT/microkernel/x86_64"
OUT="${1:-$ROOT/build/microkernel-x86_64}"
CLANG="${CLANG:-clang}"
CLANGXX="${CLANGXX:-clang++}"
LD_LLD="${LD_LLD:-ld.lld}"

mkdir -p "$OUT"

COMMON=(--target=x86_64-none-elf -ffreestanding -fno-stack-protector -fno-pic -mno-red-zone)
"$CLANG" "${COMMON[@]}" -c "$SRC/boot.S" -o "$OUT/boot.o"
"$CLANG" "${COMMON[@]}" -c "$SRC/interrupts.S" -o "$OUT/interrupts.o"
"$CLANGXX" "${COMMON[@]}" -std=c++20 -fno-exceptions -fno-rtti -fno-threadsafe-statics -Wall -Wextra -Wpedantic -Werror -c "$SRC/kernel.cpp" -o "$OUT/kernel.o"
"$LD_LLD" -nostdlib -static -z max-page-size=0x1000 -T "$SRC/linker.ld" "$OUT/boot.o" "$OUT/interrupts.o" "$OUT/kernel.o" -o "$OUT/trillion-microkernel.elf"

printf 'Built %s\n' "$OUT/trillion-microkernel.elf"
