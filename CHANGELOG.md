# Changelog

## 1.0.1 (30 December 2026)

- **Lines end cleanly.** A line used to end on a faint puff of noise, and on a louder one when it had no mark at its end. The last 56 ms after a mark such as `.`, `?` or `,` are now silent, and a line without a mark at its end is read as if it had a full stop.
- **Version numbers.** `1.2.3` is read as "one point two point three". Contributed by [rsiqueira](https://github.com/rsiqueira) in [#4](https://github.com/kantiai/kanti-tts/pull/4).
- **Accented letters.** Words such as café and naïve keep every letter. Contributed by [rsiqueira](https://github.com/rsiqueira) in [#6](https://github.com/kantiai/kanti-tts/pull/6).
- **ESP32-P4.** A build for its vector unit, measured on a real board. Contributed by [nicocesar](https://github.com/nicocesar) in [#1](https://github.com/kantiai/kanti-tts/pull/1).
- `KT_VERSION` in `engine/kt.h` holds the version.

`kt_say()`, the build options and the memory use are the same as before. The voice now takes 260,241 bytes on an ESP32-S3, up from 259,878. `test/expected.txt` is new because every line has a new ending. The length of each test sentence is the same.

## 1.0.0 (29 December 2026)

- First public version.
