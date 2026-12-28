#!/bin/bash
# SPDX-License-Identifier: Apache-2.0
# test.sh: starts the built program on Espressif's emulated ESP32-S3 without PSRAM and compares what it prints with test/expected.txt. Needs esptool and qemu-system-xtensa.
set -euo pipefail
cd "$(dirname "$0")/build"; QEMU="${QEMU:-qemu-system-xtensa}"
python3 -m esptool --chip esp32s3 merge-bin --pad-to-size 4MB -o flash.bin @flash_args > merge.txt
"$QEMU" -M esp32s3 -nographic -monitor none -drive file=flash.bin,if=mtd,format=raw -serial file:serial.txt < /dev/null > emulator.txt 2>&1 &
trap 'kill $! 2>/dev/null; wait $! 2>/dev/null || true' EXIT
for _ in $(seq "${SECONDS_MAX:-600}"); do grep -qE "^internal RAM|abort|Guru|rst:0x[^1]" serial.txt 2>/dev/null && break; sleep 1; done
tr -d '\r' < serial.txt | grep -E "^[0-9]+ [0-9]+ [0-9]+$" > got.txt || true
grep "^internal RAM" serial.txt || { tail -20 serial.txt; exit 1; }
cmp got.txt ../../../test/expected.txt && echo "50 of 50 sentences match, sample for sample (ESP32-S3 without PSRAM, emulator)"
