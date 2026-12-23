#include <nitro/types.h>

#pragma thumb on

extern const u8 itab[];
extern const u32 ktab[];
void long_from_char_md5(u32 *dst, const u8 *src, u32 len);

#define ROL(v, s) (((v) << (s)) | ((v) >> (32 - (s))))
#define FF(b, c, d) ((((c) ^ (d)) & (b)) ^ (d))
#define GG(b, c, d) ((((b) ^ (c)) & (d)) ^ (c))
#define HH(b, c, d) ((b) ^ (c) ^ (d))
#define II(b, c, d) ((~(d) | (b)) ^ (c))
#define STEP(F, a, b, c, d, n, s) { \
    u32 t = ktab[j + n]; \
    u32 f = F(b, c, d); \
    a += t + (f + x[itab[j + n]]); \
    a = b + ROL(a, s); }

void CPSi_md5_block(u32 *st, const u8 *data) {
    u32 a = st[0];
    u32 b = st[1];
    u32 c = st[2];
    u32 d = st[3];
    s32 i;
    s32 j;
    u32 x[16];
    long_from_char_md5(x, data, 0x40);
    j = 0;
    for (i = 0; i < 4; i++) {
        STEP(FF, a, b, c, d, 0, 7)
        STEP(FF, d, a, b, c, 1, 12)
        STEP(FF, c, d, a, b, 2, 17)
        STEP(FF, b, c, d, a, 3, 22)
        j += 4;
    }
    for (i = 0; i < 4; i++) {
        STEP(GG, a, b, c, d, 0, 5)
        STEP(GG, d, a, b, c, 1, 9)
        STEP(GG, c, d, a, b, 2, 14)
        STEP(GG, b, c, d, a, 3, 20)
        j += 4;
    }
    for (i = 0; i < 4; i++) {
        STEP(HH, a, b, c, d, 0, 4)
        STEP(HH, d, a, b, c, 1, 11)
        STEP(HH, c, d, a, b, 2, 16)
        STEP(HH, b, c, d, a, 3, 23)
        j += 4;
    }
    for (i = 0; i < 4; i++) {
        STEP(II, a, b, c, d, 0, 6)
        STEP(II, d, a, b, c, 1, 10)
        STEP(II, c, d, a, b, 2, 15)
        STEP(II, b, c, d, a, 3, 21)
        j += 4;
    }
    st[0] += a;
    st[1] += b;
    st[2] += c;
    st[3] += d;
}

#pragma thumb reset
