# Kanti Tiny on an ESP32-S3

Kanti Tiny is built for ESP32-S3 class chips. It matches the desktop build sample for sample in an ESP32-S3 simulator. It has not run on a real board yet, so there are no speed numbers here.

You need an ESP32-S3 with PSRAM. The voice takes 259,878 bytes of flash and 501,932 bytes of RAM. Of that RAM, 237,904 bytes are the unpacked tables, which can sit in PSRAM. The rest, about 264 KB, stays in internal memory, so use the standard caches (16 KB for code, 32 KB for data) and leave room for Wi-Fi if you need it.

## Build

Built with ESP-IDF v5.5.2 and its gcc 14.2.0.

1. Add `engine/kt.c`, `engine/g2p.c` and `engine/kt_dual_freertos.c` to your ESP-IDF component.
2. Compile `kt.c` with `-O2 -ffp-contract=off -DKT_PIE -DKT_DUAL '-DKT_WEIGHTS="kt_weights.h"'`. `KT_PIE` turns on the vector unit, `KT_DUAL` uses both cores.
3. Compile `g2p.c` with `-Os`.
4. To put the tables in PSRAM, define `KT_RAM_ATTR` as `EXT_RAM_BSS_ATTR` for `kt.c`.

## Run

**Fragment for an ESP-IDF task.** Supply your own `sink` callback. For a complete desktop program, see [`kanti.c`](../kanti.c).

```c
void kt_dual_start(void);           /* in engine/kt_dual_freertos.c */

kt_dual_start();                    /* once */
kt_init();                          /* once: unpacks the tables */
kt_say("Hello.", 1, sink, NULL);    /* from a task pinned to core 0 */
```

The sink is called on core 1 with 8 ms of sound at a time.

## Check your build

`test/expected.txt` holds the number of samples and a checksum for each line of `test/sentences.txt`, spoken with the seed `0x5EED1234`. A build that gives the same numbers is right.
