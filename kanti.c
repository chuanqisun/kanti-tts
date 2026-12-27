/* kanti "Some text." out.wav     one 24 kHz WAV
 * kanti --lines FILE             one line per sentence: number, samples, checksum of the sound (see test/expected.txt) */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "kt.h"

#define SEED 0x5EED1234u

static FILE *out;
static long count;
static uint32_t sum;

static void byte(unsigned v) { sum = (sum ^ (v & 255u)) * 16777619u; if (out) fputc((int)(v & 255u), out); }
static void sink(const int16_t *pcm, int n, void *user) {
    (void)user;
    for (int i = 0; i < n; i++) { byte((uint16_t)pcm[i]); byte((uint16_t)pcm[i] >> 8); }
    count += n;
}
static int say(const char *text) { sum = 2166136261u; count = 0; return kt_say(text, SEED, sink, NULL); }

static void u32(uint32_t v) { for (int i = 0; i < 4; i++) fputc((int)(v >> (8 * i) & 255u), out); }
static void header(uint32_t bytes) {
    static const unsigned char fmt[] = {'W','A','V','E','f','m','t',' ', 16,0,0,0, 1,0, 1,0, 0xC0,0x5D,0,0, 0x80,0xBB,0,0, 2,0, 16,0, 'd','a','t','a'};
    fwrite("RIFF", 1, 4, out); u32(36 + bytes); fwrite(fmt, 1, sizeof fmt, out); u32(bytes);
}

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: kanti \"Some text.\" out.wav\n       kanti --lines FILE\n"); return 2; }
    if (!strcmp(argv[1], "--lines")) {
        FILE *in = fopen(argv[2], "r");
        char line[2000];
        if (!in) { perror(argv[2]); return 1; }
        for (int i = 0; fgets(line, sizeof line, in); i++) {
            line[strcspn(line, "\r\n")] = 0;
            if (say(line) < 0) { fprintf(stderr, "line %d could not be spoken\n", i + 1); return 1; }
            printf("%d %ld %u\n", i + 1, count, (unsigned)sum);
        }
        fclose(in);
        return 0;
    }
    out = fopen(argv[2], "wb");
    if (!out) { perror(argv[2]); return 1; }
    header(0);
    if (say(argv[1]) <= 0) { fprintf(stderr, "that text could not be spoken\n"); return 1; }
    rewind(out);
    header((uint32_t)count * 2);
    if (fclose(out)) { perror(argv[2]); return 1; }
    printf("%s: %.2f s of speech\n", argv[2], (double)count / 24000);
    return 0;
}
