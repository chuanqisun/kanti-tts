/* SPDX-License-Identifier: Apache-2.0
 * The voice on a bare RV32IMC processor in QEMU ("virt" board): speaks the test sentences and prints number, samples and checksum like kanti.c. */
#include <stdarg.h>
#include <stdio.h>
#include <sys/reent.h>
#include "kt.h"

static const char *const lines[] = {
#include "sentences.inc"        /* made by the Makefile from test/sentences.txt */
};

static long semihost(long op, const void *arg) {
    register long a0 __asm__("a0") = op; register const void *a1 __asm__("a1") = arg;
    __asm__ volatile(".option push\n .option norvc\n .balign 16\n slli x0,x0,0x1f\n ebreak\n srai x0,x0,7\n .option pop" : "+r"(a0) : "r"(a1) : "memory");
    return a0;
}
static void put(const char *f, ...) { static char b[200]; va_list v; va_start(v, f); vsnprintf(b, sizeof b, f, v); va_end(v); semihost(4, b); }
void _exit(int code) { const long a[2] = {0x20026, code}; semihost(0x20, a); for (;;) { } }
void trap(void) { unsigned c, p; __asm__ volatile("csrr %0,mcause\n csrr %1,mepc" : "=r"(c), "=r"(p)); put("trap %u at %x\n", c, p); _exit(3); }
struct _reent *__getreent(void) { static struct _reent r = _REENT_INIT(r); return &r; }

static void checksum(const int16_t *pcm, int n, void *user) {
    uint32_t *sum = user;
    for (int i = 0; i < n; i++) { const uint16_t v = (uint16_t)pcm[i]; *sum = (*sum ^ (v & 255u)) * 16777619u; *sum = (*sum ^ (v >> 8)) * 16777619u; }
}
int main(void) {
    kt_init();
    for (unsigned i = 0; i < sizeof lines / sizeof *lines; i++) { uint32_t sum = 2166136261u; const int n = kt_say(lines[i], 0x5EED1234u, checksum, &sum); put("%u %d %u\n", i + 1, n, (unsigned)sum); }
    return 0;
}
