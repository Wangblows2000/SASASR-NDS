#include <nitro/types.h>
#include "w34/sha1.h"

#pragma thumb on

void GSSHA1PadMessage(W34Sha1 *ctx);

s32 GSSHA1Result(W34Sha1 *ctx, u8 *digest) {
    s32 i;
    if (ctx == 0 || digest == 0) {
        return 1;
    }
    if (ctx->corrupted != 0) {
        return ctx->corrupted;
    }
    if (ctx->computed == 0) {
        GSSHA1PadMessage(ctx);
        for (i = 0; i < 64; i++) {
            ctx->block[i] = 0;
        }
        ctx->lenLow = 0;
        ctx->lenHigh = 0;
        ctx->computed = 1;
    }
    for (i = 0; i < 20; i++) {
        digest[i] = ctx->h[i >> 2] >> ((3 - (i & 3)) * 8);
    }
    return 0;
}

#pragma thumb reset
