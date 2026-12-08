#include <nitro/types.h>
#include <w47/sha1.h>

#pragma thumb on

extern void (*data_02113c48)(W47_Sha1Ctx *ctx);
void func_020d5208(const void *src, void *dst, u32 size);

void func_020d07c8(W47_Sha1Ctx *ctx, const void *data, u32 len) {
    const u8 *p = (const u8 *)data;
    while (len != 0) {
        u32 k = 64 - ctx->count;
        if (k > len) {
            k = len;
        }
        func_020d5208(p, ctx->block + ctx->count, k);
        p += k;
        len -= k;
        ctx->count += k;
        if (ctx->count >= 64) {
            data_02113c48(ctx);
            ctx->count = 0;
            if (++ctx->blocksLo == 0) {
                ++ctx->blocksHi;
            }
        }
    }
}

#pragma thumb reset
