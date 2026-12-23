#include <nitro/types.h>
#include <w47/sha1.h>

#pragma thumb on

extern void (*sProcessBlockFunc_sha1)(W47_Sha1Ctx *ctx);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

void MATH_SHA1Update(W47_Sha1Ctx *ctx, const void *data, u32 len) {
    const u8 *p = (const u8 *)data;
    while (len != 0) {
        u32 k = 64 - ctx->count;
        if (k > len) {
            k = len;
        }
        MI_CpuCopy8(p, ctx->block + ctx->count, k);
        p += k;
        len -= k;
        ctx->count += k;
        if (ctx->count >= 64) {
            sProcessBlockFunc_sha1(ctx);
            ctx->count = 0;
            if (++ctx->blocksLo == 0) {
                ++ctx->blocksHi;
            }
        }
    }
}

#pragma thumb reset
