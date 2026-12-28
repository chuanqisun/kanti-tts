#!/bin/bash
# SPDX-License-Identifier: Apache-2.0
# emulator.sh OUT N: starts the built program on Espressif's emulated ESP32-C3 and lets listen.py check the first N test sentences.
# The times it prints come from the emulator, not from a board.
set -euo pipefail
cd "$(dirname "$0")"
OUT="$(cd "$1" && pwd)"; BUILD="${BUILD:-../build}"; PORT="${PORT:-5599}"
[ -f "$BUILD/flash_args" ] || { echo "Run idf.py build first" >&2; exit 1; }
(cd "$BUILD" && python3 -m esptool --chip esp32c3 merge-bin --pad-to-size 4MB -o "$OUT/flash.bin" @flash_args > "$OUT/merge.txt")
# one instruction takes 8 ns inside, so that the clock of the board follows the work and not this computer
"$QEMU" -M esp32c3 -nographic -monitor none -drive "file=$OUT/flash.bin,if=mtd,format=raw" -icount shift=3,align=off,sleep=off \
    -serial "tcp:127.0.0.1:$PORT,server=on,wait=on" < /dev/null > "$OUT/emulator.txt" 2>&1 &
trap 'kill $! 2>/dev/null; wait $! 2>/dev/null || true' EXIT
for _ in $(seq 50); do grep -q . "$OUT/emulator.txt" && break; sleep 0.1; done
python3 ../listen.py --port "socket://127.0.0.1:$PORT" --test "$2"
