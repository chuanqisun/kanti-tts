/* SPDX-License-Identifier: Apache-2.0
 * kt_pf.h against the computer's own single precision floats: random numbers of all kinds, near ties, near cancellation. pf_test [million rounds] */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kt_pf.h"
const uint8_t kt_clz8[256] = {
#include "kt_clz8.inc"
};
static uint64_t rs = 88172645463325252ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static float mk(int spread) {                                     /* a float with an exponent near 1 and often a simple or an extreme mantissa */
    union { float f; uint32_t u; } v; uint32_t m = rnd() & 0x7FFFFF; const uint32_t k = rnd();
    switch (k & 7) { case 0: m &= 0x7FF000; break; case 1: m = 0; break; case 2: m = 0x7FFFFF; break; case 3: m |= 0x7FFF00; break; case 4: m &= 0xFF; break; default: break; }
    if ((k >> 3 & 63) == 0) return 0.0f;
    v.u = (k >> 31) << 31 | (uint32_t)(127 + (int)(rnd() % (unsigned)(spread + (spread < 19 ? spread : 19) + 1)) - spread) << 23 | m; return v.f;
}
static uint32_t bits(float f) { union { float f; uint32_t u; } v; v.f = f; return f == 0.0f ? 0 : v.u; }
static unsigned long bad;
static void eq(const char *w, pf g, float want, float a, float b) { if (want != 0.0f && (fabsf(want) > 0x1p40f || fabsf(want) < 0x1p-86f)) return;      /* outside the range of the form */
    if (p2u(g) != bits(want)) { if (bad++ < 10) printf("%s(%a, %a) = %a, not %a\n", w, a, b, (double)p2f(g), want); } if (g && !(g & ~127)) bad++; }
int main(int c, char **v) {
    const long n = (c > 1 ? atol(v[1]) : 20) * 1000000L;
    for (long i = 0; i < n; i++) {
        const int sp = i & 1 ? 3 : i & 2 ? 12 : 34; volatile float a = mk(sp), b = mk(sp); const uint32_t k = rnd();
        if ((k & 15) == 1) b = -a; if ((k & 15) == 2) { union { float f; uint32_t u; } w; w.f = a; if (a != 0.0f) { w.u ^= 0x80000000u | (k >> 28); b = w.f; } }
        const pf A = f2p(a), B = f2p(b); volatile float r;
        if (p2u(A) != bits(a)) bad++;
        r = a + b; eq("add", padd(A, B), r, a, b); r = a - b; eq("sub", psub(A, B), r, a, b); r = a * b; eq("mul", pmul(A, B), r, a, b);
        eq("neg", pneg(A), -a, a, 0); eq("neg2", padd(pneg(A), B), b - a, a, b); r = a * 0.125f; eq("scale", pscale(A, -3), r, a, 0);
        if ((pkey(A) > pkey(B)) != (fabsf(a) > fabsf(b))) bad++; eq("key", key2p(pkey(A)), fabsf(a), a, 0); if (pless(A, B) != (a < b)) bad++;
        const int32_t q = (int32_t)(k & 0xFFFFFF) >> (rnd() % 24), s = rnd() & 1 ? -q : q; eq("i2p", i2p(s), (float)s, (float)s, 0);
        if (fabsf(a) < 4194304.0f && p2i(A) != (int)rintf(a)) { if (bad++ < 10) printf("p2i(%a) = %d, not %d\n", a, p2i(A), (int)rintf(a)); }
        const float h = (float)s * 0.5f; if (fabsf(h) < 4194304.0f && p2i(f2p(h)) != (int)rintf(h)) { if (bad++ < 10) printf("p2i(%a)\n", h); }
        {   /* the taken-apart form, also with results fed back in */
            const uf x = unp(A), y = unp(B); uf d, e; r = a + b; eq("uadd", pack(uadd(x, y)), r, a, b); r = a - b; eq("usub", pack(usub(x, y)), r, a, b); usd(x, y, &d, &e); r = a + b; eq("usd+", pack(d), r, a, b); r = a - b; eq("usd-", pack(e), r, a, b);
            const uf p = umul(A, B); volatile float m = a * b; eq("umul", pack(p), m, a, b); volatile float t = a * a, w = m + t; if (fabsf(t) > 0x1p-60f && fabsf(m) > 0x1p-60f) { eq("umul+umul", pack(uadd(p, umul(A, A))), w, a, b); w = m - t; eq("umul-umul", pack(usub(p, umul(A, A))), w, a, b); }
            w = m - t; volatile float g = w + a; if (fabsf(t) > 0x1p-60f && fabsf(m) > 0x1p-60f) eq("chain", pack(uadd(usub(p, umul(A, A)), x)), g, a, b); g = w + w; eq("double", pack(uadd(usub(p, umul(A, A)), usub(p, umul(A, A)))), g, a, b); eq("zero", pack(usub(p, p)), 0.0f, a, b); eq("0+x", pack(uadd(usub(p, p), x)), a, a, b);
        }
        /* results fed back: the second spelling of powers of two */
        const pf P = pmul(A, B); r = a * b; volatile float r2 = r + a; eq("mul-add", padd(P, A), r2, a, b); r2 = r * r; if (fabsf(r) < 1e6f && fabsf(r) > 1e-12f) eq("sq", pmul(P, P), r2, a, b);
    }
    printf("%ld million rounds, %lu wrong\n", n / 1000000, bad); return bad != 0;
}
