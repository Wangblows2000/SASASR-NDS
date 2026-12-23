#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/ssl_md5.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void char_from_long_md5(s32 p0, s32 p1, s32 p2) {
    MI_CpuCopy8((const void *)p1, (void *)p0, p2);
}

void long_from_char_md5(s32 p0, s32 p1, s32 p2) {
    MI_CpuCopy8((const void *)p1, (void *)p0, p2);
}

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
    long_from_char_md5((s32)x, (s32)data, 0x40);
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

void CPSi_md5_init(u8 *p0) {
    MI_CpuFill8(p0, 0, 0x58);
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
}

void CPSi_md5_calc(CPSMd5Ctx *c, const u8 *in, u32 len) {
    u32 idx;
    u32 i;
    u32 part;
    idx = (c->count[0] >> 3) & 0x3f;
    if ((c->count[0] += len << 3) < (len << 3))
        c->count[1]++;
    c->count[1] += len >> 29;
    part = 0x40 - idx;
    if (len >= part) {
        MI_CpuCopy8(in, &c->buffer[idx], part);
        idx = 0;
        CPSi_md5_block((u32 *)c, c->buffer);
        for (i = part; i + 0x3f < len; i += 0x40)
            CPSi_md5_block((u32 *)c, &in[i]);
    } else {
        i = 0;
    }
    MI_CpuCopy8(&in[i], &c->buffer[idx], len - i);
}

void CPSi_md5_result(CPSMd5Ctx *c, u8 *out) {
    s32 idx;
    s32 n;
    char_from_long_md5((s32)out, (s32)c->count, 8);
    idx = (c->count[0] >> 3) & 0x3f;
    if (idx < 0x38)
        n = 0x38 - idx;
    else
        n = 0x78 - idx;
    CPSi_md5_calc(c, padding_md5, n);
    CPSi_md5_calc(c, out, 8);
    char_from_long_md5((s32)out, (s32)c->state, 0x10);
}
#pragma thumb reset

