#include <nitro/types.h>
#include "libs/GameSpy/common/md5c.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"

#pragma thumb on

void MD5Init(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
}

void MD5Update(MD5_CTX *ctx, const u8 *in, u32 len) {
    u32 idx;
    u32 i;
    u32 part;
    idx = (ctx->count[0] >> 3) & 0x3f;
    if ((ctx->count[0] += len << 3) < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;
    part = 64 - idx;
    if (len >= part) {
        ((void (*)(void *, const void *, u32))MD5_memcpy)(&ctx->buffer[idx], in, part);
        MD5Transform(ctx, ctx->buffer);
        for (i = part; i + 63 < len; i += 64) {
            MD5Transform(ctx, &in[i]);
        }
        idx = 0;
    } else {
        i = 0;
    }
    ((void (*)(void *, const void *, u32))MD5_memcpy)(&ctx->buffer[idx], &in[i], len - i);
}

void MD5Final(u8 *digest, MD5_CTX *ctx) {
    u8 bits[8];
    u32 idx;
    u32 pad;
    Encode_md5c(bits, ctx->count, 8);
    idx = (ctx->count[0] >> 3) & 0x3f;
    pad = (idx < 56) ? (56 - idx) : (120 - idx);
    MD5Update(ctx, PADDING_md5c, pad);
    MD5Update(ctx, bits, 8);
    Encode_md5c(digest, ctx->state, 16);
    ((void (*)(void *, s32, u32))MD5_memset)(ctx, 0, sizeof(*ctx));
}

#define ROL32(v, s) (((v) << (s)) | ((v) >> (32 - (s))))
#define MF(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define MG(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define MH(x, y, z) ((x) ^ (y) ^ (z))
#define MI(x, y, z) ((y) ^ ((x) | ~(z)))
#define STEP(fn, a, b, c, d, w, s, k) \
    { (a) += fn((b), (c), (d)) + (w) + (u32)(k); (a) = ROL32((a), (s)); (a) += (b); }

void MD5Transform(MD5_CTX *ctx, const u8 *block) {
    u32 a = ctx->state[0];
    u32 b = ctx->state[1];
    u32 c = ctx->state[2];
    u32 d = ctx->state[3];
    u32 w[16];

    Decode_md5c(w, block, 64);

    STEP(MF, a, b, c, d, w[0], 7, 0xd76aa478);
    STEP(MF, d, a, b, c, w[1], 12, 0xe8c7b756);
    STEP(MF, c, d, a, b, w[2], 17, 0x242070db);
    STEP(MF, b, c, d, a, w[3], 22, 0xc1bdceee);
    STEP(MF, a, b, c, d, w[4], 7, 0xf57c0faf);
    STEP(MF, d, a, b, c, w[5], 12, 0x4787c62a);
    STEP(MF, c, d, a, b, w[6], 17, 0xa8304613);
    STEP(MF, b, c, d, a, w[7], 22, 0xfd469501);
    STEP(MF, a, b, c, d, w[8], 7, 0x698098d8);
    STEP(MF, d, a, b, c, w[9], 12, 0x8b44f7af);
    STEP(MF, c, d, a, b, w[10], 17, 0xffff5bb1);
    STEP(MF, b, c, d, a, w[11], 22, 0x895cd7be);
    STEP(MF, a, b, c, d, w[12], 7, 0x6b901122);
    STEP(MF, d, a, b, c, w[13], 12, 0xfd987193);
    STEP(MF, c, d, a, b, w[14], 17, 0xa679438e);
    STEP(MF, b, c, d, a, w[15], 22, 0x49b40821);

    STEP(MG, a, b, c, d, w[1], 5, 0xf61e2562);
    STEP(MG, d, a, b, c, w[6], 9, 0xc040b340);
    STEP(MG, c, d, a, b, w[11], 14, 0x265e5a51);
    STEP(MG, b, c, d, a, w[0], 20, 0xe9b6c7aa);
    STEP(MG, a, b, c, d, w[5], 5, 0xd62f105d);
    STEP(MG, d, a, b, c, w[10], 9, 0x02441453);
    STEP(MG, c, d, a, b, w[15], 14, 0xd8a1e681);
    STEP(MG, b, c, d, a, w[4], 20, 0xe7d3fbc8);
    STEP(MG, a, b, c, d, w[9], 5, 0x21e1cde6);
    STEP(MG, d, a, b, c, w[14], 9, 0xc33707d6);
    STEP(MG, c, d, a, b, w[3], 14, 0xf4d50d87);
    STEP(MG, b, c, d, a, w[8], 20, 0x455a14ed);
    STEP(MG, a, b, c, d, w[13], 5, 0xa9e3e905);
    STEP(MG, d, a, b, c, w[2], 9, 0xfcefa3f8);
    STEP(MG, c, d, a, b, w[7], 14, 0x676f02d9);
    STEP(MG, b, c, d, a, w[12], 20, 0x8d2a4c8a);

    STEP(MH, a, b, c, d, w[5], 4, 0xfffa3942);
    STEP(MH, d, a, b, c, w[8], 11, 0x8771f681);
    STEP(MH, c, d, a, b, w[11], 16, 0x6d9d6122);
    STEP(MH, b, c, d, a, w[14], 23, 0xfde5380c);
    STEP(MH, a, b, c, d, w[1], 4, 0xa4beea44);
    STEP(MH, d, a, b, c, w[4], 11, 0x4bdecfa9);
    STEP(MH, c, d, a, b, w[7], 16, 0xf6bb4b60);
    STEP(MH, b, c, d, a, w[10], 23, 0xbebfbc70);
    STEP(MH, a, b, c, d, w[13], 4, 0x289b7ec6);
    STEP(MH, d, a, b, c, w[0], 11, 0xeaa127fa);
    STEP(MH, c, d, a, b, w[3], 16, 0xd4ef3085);
    STEP(MH, b, c, d, a, w[6], 23, 0x04881d05);
    STEP(MH, a, b, c, d, w[9], 4, 0xd9d4d039);
    STEP(MH, d, a, b, c, w[12], 11, 0xe6db99e5);
    STEP(MH, c, d, a, b, w[15], 16, 0x1fa27cf8);
    STEP(MH, b, c, d, a, w[2], 23, 0xc4ac5665);

    STEP(MI, a, b, c, d, w[0], 6, 0xf4292244);
    STEP(MI, d, a, b, c, w[7], 10, 0x432aff97);
    STEP(MI, c, d, a, b, w[14], 15, 0xab9423a7);
    STEP(MI, b, c, d, a, w[5], 21, 0xfc93a039);
    STEP(MI, a, b, c, d, w[12], 6, 0x655b59c3);
    STEP(MI, d, a, b, c, w[3], 10, 0x8f0ccc92);
    STEP(MI, c, d, a, b, w[10], 15, 0xffeff47d);
    STEP(MI, b, c, d, a, w[1], 21, 0x85845dd1);
    STEP(MI, a, b, c, d, w[8], 6, 0x6fa87e4f);
    STEP(MI, d, a, b, c, w[15], 10, 0xfe2ce6e0);
    STEP(MI, c, d, a, b, w[6], 15, 0xa3014314);
    STEP(MI, b, c, d, a, w[13], 21, 0x4e0811a1);
    STEP(MI, a, b, c, d, w[4], 6, 0xf7537e82);
    STEP(MI, d, a, b, c, w[11], 10, 0xbd3af235);
    STEP(MI, c, d, a, b, w[2], 15, 0x2ad7d2bb);
    STEP(MI, b, c, d, a, w[9], 21, 0xeb86d391);

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;

    ((void (*)(void *, s32, u32))MD5_memset)(w, 0, sizeof(w));
}

void Encode_md5c(u8 *out, u32 *in, u32 len) {
    u32 i;
    u32 j;
    for (i = 0, j = 0; j < len; i++, j += 4) {
        out[j] = in[i];
        out[j + 1] = in[i] >> 8;
        out[j + 2] = in[i] >> 16;
        out[j + 3] = in[i] >> 24;
    }
}

void Decode_md5c(u32 *out, const u8 *in, u32 len) {
    u32 i;
    u32 j;
    for (i = 0, j = 0; j < len; i++, j += 4) {
        out[i] = (u32)in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}

void MD5_memcpy(void) {
    ((s32 (*)())memcpy)();
}

void MD5_memset(void) {
    ((s32 (*)())memset)();
}

void MD5Print(u8 *in, char *out) {
    u32 i;
    for (i = 0; i < 16; i++) {
        out[i * 2] = sHexDigits_md5c[(u32)in[i] >> 4];
        out[i * 2 + 1] = sHexDigits_md5c[in[i] % 16];
    }
    out[32] = 0;
}

void MD5Digest(const u8 *data, u32 len, char *out) {
    MD5_CTX ctx;
    u8 digest[16];
    MD5Init((u8 *)&ctx);
    MD5Update(&ctx, data, len);
    MD5Final(digest, &ctx);
    MD5Print(digest, out);
}

#pragma thumb reset

