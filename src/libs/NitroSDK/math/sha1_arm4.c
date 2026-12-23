#include <nitro/types.h>
#include "libs/NitroSDK/math/sha1_arm4.h"

#define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

/* SHA-1 block transform: ctx[0..4] is the state, the 64-byte block follows it. */
void DGTi_hash2_arm4_small(u32 *ctx) {
    const u8 *p = (const u8 *)&ctx[5];
    u32 w[16];
    u32 a, b, c, d, e;
    s32 i;

    for (i = 0; i < 16; i++, p += 4) {
        w[i] = ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
    }
    a = ctx[0];
    b = ctx[1];
    c = ctx[2];
    d = ctx[3];
    e = ctx[4];
    for (i = 0; i < 80; i++) {
        u32 t;
        if (i >= 16) {
            t = w[(i - 3) & 15] ^ w[(i - 8) & 15] ^ w[(i - 14) & 15] ^ w[i & 15];
            w[i & 15] = ROL(t, 1);
        }
        if (i < 20) {
            t = ((b & c) | (~b & d)) + 0x5a827999;
        } else if (i < 40) {
            t = (b ^ c ^ d) + 0x6ed9eba1;
        } else if (i < 60) {
            t = ((b & c) | (b & d) | (c & d)) + 0x8f1bbcdc;
        } else {
            t = (b ^ c ^ d) + 0xca62c1d6;
        }
        t += ROL(a, 5) + e + w[i & 15];
        e = d;
        d = c;
        c = ROL(b, 30);
        b = a;
        a = t;
    }
    ctx[0] += a;
    ctx[1] += b;
    ctx[2] += c;
    ctx[3] += d;
    ctx[4] += e;
}
