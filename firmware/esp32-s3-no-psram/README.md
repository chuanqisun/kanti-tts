# Test: Kanti Tiny on an ESP32-S3 without PSRAM

This program speaks the 50 sentences of [`test/sentences.txt`](../../test/sentences.txt) on both cores and prints a checksum for each. It makes no sound. What it is for and what it showed: [docs/ESP32-S3.md](../../docs/ESP32-S3.md#without-psram).

Run `make tables` in the main folder of the project. Then, with ESP-IDF v6.1.1 and Espressif's QEMU installed, in this folder:

```sh
idf.py build
bash test.sh
```

`test.sh` compares the result with the desktop build. It takes about a minute.

On a real board, use `idf.py flash monitor` and compare the lines with [`test/expected.txt`](../../test/expected.txt). It has not run on a real board yet.

The files in this folder are ours, under [Apache-2.0](../../LICENSE). What ESP-IDF adds to your build: [licences](../esp32-c3/LICENCES.md#what-your-build-adds).
