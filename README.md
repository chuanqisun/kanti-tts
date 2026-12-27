# Kanti Tiny

[![Type a sentence and hear it made in your browser](assets/card.png)](https://kantiai.com/#try)

**English text to speech in 254 KB, engine included.** Plain C99, no memory allocation, 24 kHz sound, Apache-2.0.

| Press play | |
|---|---|
| [▶ I do the visual design, my partner does the technical design.](https://kantiai.com/?sample=bench-2#listen) | [WAV](samples/visual-design.wav) |
| [▶ Leave the switch in the off position until all the cables are plugged in safely.](https://kantiai.com/?sample=fresh-3#listen) | [WAV](samples/power-switch.wav) |
| [▶ Type your own sentence](https://kantiai.com/#try) | runs in your browser |

## Say something

```sh
git clone https://github.com/kantiai/kanti-tts && cd kanti-tts
make say TEXT="Your coffee is ready."
```

This builds the engine, writes `kanti.wav` and plays it. It needs a C compiler and `make`, on a Mac or on Linux. `make test` speaks 50 sentences and checks every sample.

## Use it in your program

```c
#include "kt.h"

static void sink(const int16_t *pcm, int n, void *user) {
    /* up to 192 samples at a time, 24 kHz mono: hand them to your sound driver */
}

kt_init();                                      /* once, at power-up */
kt_say("The door is open.", 1, sink, NULL);
```

```sh
cc -O3 -std=c99 -ffp-contract=off -Iengine '-DKT_WEIGHTS="kt_weights.h"' app.c engine/kt.c engine/g2p.c -lm
```

There is no Python, no model file to load and no operating system call. The engine reads numbers, prices, times, dates and measurements such as `5 km` as words.

## Voices

| Voice | Size | What is counted | Sound | Made for | Licence |
|---|---:|---|---|---|---|
| **Kanti Tiny** | 254 KB (259,878 bytes) | voice, engine code, dictionary and rules | 24 kHz | ESP32-S3 with PSRAM | Apache-2.0 |
| **Kanti Small** | 5.4 MB (5,678,184 bytes) | voice, dictionary and rules, without engine code | 24 kHz | ESP32-S3 with 8 MB PSRAM | Not in this repo. [Listen](https://kantiai.com/#try) |

What the 259,878 bytes hold, built for an ESP32-S3:

| Part | Bytes |
|---|---:|
| Voice weights | 189,893 |
| Lookup tables | 2,417 |
| Voice engine code | 12,670 |
| Dictionary and rules | 35,376 |
| Code of the word rules | 19,522 |
| **Total** | **259,878** |

It uses about 0.5 MB of working memory. The weights are also in [`weights/kanti-tiny.safetensors`](weights/kanti-tiny.safetensors) as 32-bit floats, if you want to look inside or train further.

## On a chip

**ESP32-S3:** Kanti Tiny is built for ESP32-S3 class chips. It matches the desktop build sample for sample in an ESP32-S3 simulator. It has not run on a real board yet, so there are no speed numbers here. [How to build it](docs/ESP32-S3.md).

**ESP8266:** Our earlier 16 kHz voice (240,790 bytes) took 42.0 seconds to say "Hello, I am Kanti." That is 1.62 seconds of speech, worked out on a Wi-Fi chip from 2014. [The numbers and the wiring](docs/ESP8266.md).

## Good to know

- English only.
- For initials that look like units, write the letter names in C. For example, use `Welcome back, em bee.`
- Common words are right far more often than rare ones: in our tests about 1 in 5 rare words and more than 1 in 3 rare names came out wrong. You can respell a word to fix it.
- Kanti Tiny learned from speech made by [Ming-3.0-tts-0.5B](https://huggingface.co/inclusionAI) (MIT). [Kokoro 82M](https://huggingface.co/hexgrad/Kokoro-82M) (Apache-2.0) helped time the training clips. The dictionary is made from the [CMU Pronouncing Dictionary](http://www.speech.cs.cmu.edu/cgi-bin/cmudict).

## Licence

Code, weights and docs: [Apache-2.0](LICENSE). Ship [`CMUDICT-LICENSE`](CMUDICT-LICENSE) and [`NOTICE`](NOTICE) with your product. Samples: [CC0](samples/LICENSE). The name Kanti and the logo are not part of the licence, so please give a fork its own name.

Want your own voice, or help with a board? [desk@kantiai.com](mailto:desk@kantiai.com)
