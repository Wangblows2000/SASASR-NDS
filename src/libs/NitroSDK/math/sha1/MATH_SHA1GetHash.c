#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSha_020d084c {
    u32 h[5];      /* 0x00 */
    u8 buf[0x40];  /* 0x14 */
    u32 pos;       /* 0x54 */
    u32 lo;        /* 0x58 */
    u32 hi;        /* 0x5c */
} UnkSha_020d084c;

extern u8 sPadding_sha1[];
extern u8 data_02102831[];

void MATH_SHA1Update(UnkSha_020d084c *c, const void *data, u32 len);
void MATHi_SHA1Fill(UnkSha_020d084c *c, u32 val, u32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 len);

static inline u32 Swap(u32 x) {
    return ((x << 24) & 0xff000000) | (((x << 8) & 0x00ff0000) | ((u8)(x >> 24) | ((x >> 8) & 0x0000ff00)));
}

void MATH_SHA1GetHash(UnkSha_020d084c *c, void *digest) {
    u32 len[2];

    len[1] = Swap((c->lo << 9) + (c->pos << 3));
    len[0] = Swap((c->hi << 9) + (c->lo >> 23));
    MATH_SHA1Update(c, sPadding_sha1, 1);
    if (0x40 - c->pos < 8) {
        MATH_SHA1Update(c, data_02102831, 0x40 - c->pos);
    }
    MATHi_SHA1Fill(c, 0, 0x38 - c->pos);
    MATH_SHA1Update(c, len, 8);
    c->h[0] = Swap(c->h[0]);
    c->h[1] = Swap(c->h[1]);
    c->h[2] = Swap(c->h[2]);
    c->h[3] = Swap(c->h[3]);
    c->h[4] = Swap(c->h[4]);
    MI_CpuCopy8(c, digest, 0x14);
}

#pragma thumb reset
