#include <nitro/types.h>
#include "libs/NitroSDK/math/sha1.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void MATH_SHA1Init(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x58) = 0;
    *(u32 *)((u8 *)p0 + 0x5c) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
    *(u32 *)((u8 *)p0 + 0x10) = 0xc3d2e1f0;
}

void MATH_SHA1Update(MATHSHA1Context *ctx, const void *data, u32 len) {
    const u8 *p = (const u8 *)data;
    while (len != 0) {
        u32 k = 64 - ctx->blockIndex;
        if (k > len) {
            k = len;
        }
        MI_CpuCopy8(p, ctx->block + ctx->blockIndex, k);
        p += k;
        len -= k;
        ctx->blockIndex += k;
        if (ctx->blockIndex >= 64) {
            sProcessBlockFunc_sha1(ctx);
            ctx->blockIndex = 0;
            if (++ctx->blocksLow == 0) {
                ++ctx->blocksHigh;
            }
        }
    }
}

static inline u32 Swap(u32 x) {
    return ((x << 24) & 0xff000000) | (((x << 8) & 0x00ff0000) | ((u8)(x >> 24) | ((x >> 8) & 0x0000ff00)));
}

void MATH_SHA1GetHash(MATHSHA1Context *c, void *digest) {
    u32 len[2];

    len[1] = Swap((c->blocksLow << 9) + (c->blockIndex << 3));
    len[0] = Swap((c->blocksHigh << 9) + (c->blocksLow >> 23));
    MATH_SHA1Update(c, sPadding_sha1, 1);
    if (0x40 - c->blockIndex < 8) {
        MATH_SHA1Update(c, data_02102831, 0x40 - c->blockIndex);
    }
    MATHi_SHA1Fill(c, 0, 0x38 - c->blockIndex);
    MATH_SHA1Update(c, len, 8);
    c->h[0] = Swap(c->h[0]);
    c->h[1] = Swap(c->h[1]);
    c->h[2] = Swap(c->h[2]);
    c->h[3] = Swap(c->h[3]);
    c->h[4] = Swap(c->h[4]);
    MI_CpuCopy8(c, digest, 0x14);
}

void MATH_CalcSHA1(void *digest, const void *data, u32 len) {
    MATHSHA1Context ctx;
    MATH_SHA1Init((u8 *)&ctx);
    MATH_SHA1Update(&ctx, data, len);
    MATH_SHA1GetHash(&ctx, digest);
}

void MATH_CalcHMACSHA1(void *digest, const void *data, u32 len, const void *key, u32 keyLen) {
    MATHSHA1Context ctx;
    u8 work[20];
    UnkStruct_020d09cc param = sHmacParam_sha1;
    param.ctx = &ctx;
    param.work = work;
    param.init = ((void (*)(MATHSHA1Context *))MATH_SHA1Init);
    param.update = MATH_SHA1Update;
    param.final = MATH_SHA1GetHash;
    MATHi_CalcHMAC(digest, data, len, key, keyLen, (MATHiHMACParam *)&param);
}

void MATHi_CalcHMAC(u8 *out, const u8 *data, u32 dataLen, const u8 *key, u32 keyLen, MATHiHMACParam *h) {
    u8 khash[0x40];
    u8 ipad[0x40];
    u8 opad[0x40];
    u32 i;

    if (out == NULL || data == NULL || dataLen == 0 || key == NULL || keyLen == 0 || h == NULL) {
        return;
    }
    if (keyLen > h->blockLength) {
        h->init(h->context);
        h->update(h->context, key, keyLen);
        key = khash;
        h->getHash(h->context, khash);
        keyLen = h->digestLength;
    }
    for (i = 0; i < keyLen; i++) {
        ipad[i] = key[i] ^ 0x36;
    }
    for (; i < h->blockLength; i++) {
        ipad[i] = 0x36;
    }
    h->init(h->context);
    h->update(h->context, ipad, h->blockLength);
    h->update(h->context, data, dataLen);
    h->getHash(h->context, h->digestWork);
    for (i = 0; i < keyLen; i++) {
        opad[i] = key[i] ^ 0x5c;
    }
    for (; i < h->blockLength; i++) {
        opad[i] = 0x5c;
    }
    h->init(h->context);
    h->update(h->context, opad, h->blockLength);
    h->update(h->context, h->digestWork, h->digestLength);
    h->getHash(h->context, out);
}

#pragma thumb reset

