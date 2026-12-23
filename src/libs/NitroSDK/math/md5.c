#include <nitro/types.h>
#include "libs/NitroSDK/math/md5.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

static inline u32 ROTL_V(u32 v, int s) { return (v << s) | (v >> (32 - s)); }

static inline u32 F_020d026c(u32 x, u32 y, u32 z) { return (x & y) | (~x & z); }
static inline u32 G_020d026c(u32 x, u32 y, u32 z) { return (x & z) | (y & ~z); }
static inline u32 H_020d026c(u32 x, u32 y, u32 z) { return x ^ y ^ z; }
static inline u32 I_020d026c(u32 x, u32 y, u32 z) { return y ^ (x | ~z); }

void MATHi_MD5ProcessBlock(MATHMD5Context *ctx) {
    u32 a = ctx->state[0];
    u32 b = ctx->state[1];
    u32 c = ctx->state[2];
    u32 d = ctx->state[3];
    const u32 *x = ((u32 *)&ctx->buffer);
    const u32 *p = x;
    const u32 *k = sSineTable_md5;
    const u32 *idx;
    int i;
    int n;
    int m;
    int j;
    u32 v;

    for (i = 0; i < 4; i++) {
        a = b + ROTL_V(a + F_020d026c(b, c, d) + *p++ + *k++, 7);
        d = a + ROTL_V(d + F_020d026c(a, b, c) + *p++ + *k++, 12);
        c = d + ROTL_V(c + F_020d026c(d, a, b) + *p++ + *k++, 17);
        b = c + ROTL_V(b + F_020d026c(c, d, a) + *p++ + *k++, 22);
    }
    idx = sMessageIndex_md5;
    for (j = 0; j < 4; j++) {
        a = b + ROTL_V(a + G_020d026c(b, c, d) + x[*idx++] + *k++, 5);
        d = a + ROTL_V(d + G_020d026c(a, b, c) + x[*idx++] + *k++, 9);
        c = d + ROTL_V(c + G_020d026c(d, a, b) + x[*idx++] + *k++, 14);
        b = c + ROTL_V(b + G_020d026c(c, d, a) + x[*idx++] + *k++, 20);
    }
    for (m = 0; m < 4; m++) {
        a = b + ROTL_V(a + H_020d026c(b, c, d) + x[*idx++] + *k++, 4);
        d = a + ROTL_V(d + H_020d026c(a, b, c) + x[*idx++] + *k++, 11);
        c = d + ROTL_V(c + H_020d026c(d, a, b) + x[*idx++] + *k++, 16);
        b = c + ROTL_V(b + H_020d026c(c, d, a) + x[*idx++] + *k++, 23);
    }
    for (n = 0; n < 4; n++) {
        a = b + ROTL_V(a + I_020d026c(b, c, d) + x[*idx++] + *k++, 6);
        d = a + ROTL_V(d + I_020d026c(a, b, c) + x[*idx++] + *k++, 10);
        c = d + ROTL_V(c + I_020d026c(d, a, b) + x[*idx++] + *k++, 15);
        b = c + ROTL_V(b + I_020d026c(c, d, a) + x[*idx++] + *k++, 21);
    }
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}

void MATH_MD5Init(u8 *p0) {
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
}

void MATH_MD5Update(MATHMD5Context *ctx, const void *data, u32 len) {
    u32 idx;
    u32 space;
    s32 n;
    const u8 *p;
    idx = (u32)ctx->length & 0x3f;
    ctx->length += len;
    space = 64 - idx;
    if (space > len) {
        if (len != 0) {
            MI_CpuCopy8(data, ctx->buffer + idx, len);
        }
        return;
    }
    MI_CpuCopy8(data, ctx->buffer + idx, space);
    MATHi_MD5ProcessBlock(ctx);
    p = (const u8 *)data + space;
    len -= space;
    for (n = (s32)(len >> 6); n > 0; n--) {
        MI_CpuCopy8(p, ctx->buffer, 64);
        p += 64;
        MATHi_MD5ProcessBlock(ctx);
    }
    if (len & 0x3f) {
        MI_CpuCopy8(p, ctx->buffer, len & 0x3f);
    }
}

void MATH_MD5GetHash(MATHMD5Context *ctx, void *digest) {
    u64 bits = ctx->length << 3;
    u32 idx;
    u32 space;
    MATH_MD5Update(ctx, sPadding_md5, 1);
    idx = (u32)(ctx->length & 0x3f);
    space = 64 - idx;
    if (space < 8) {
        MI_CpuFill8(ctx->buffer + idx, 0, space);
        MATHi_MD5ProcessBlock(ctx);
        idx = 0;
        space = 64;
    }
    if (space > 8) {
        MI_CpuFill8(ctx->buffer + idx, 0, space - 8);
    }
    *(u64 *)(ctx->buffer + 56) = bits;
    MATHi_MD5ProcessBlock(ctx);
    MI_CpuCopy8(ctx, digest, 16);
    MI_CpuFill8(ctx, 0, sizeof(MATHMD5Context));
}

#pragma thumb reset

