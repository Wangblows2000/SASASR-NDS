#include <nitro/types.h>
#include "w34/sha1.h"

#pragma thumb on

void GSSHA1ProcessMessageBlock(W34Sha1 *ctx);

s32 GSSHA1Input(W34Sha1 *ctx, const u8 *msg, u32 len) {
    if (len == 0) {
        return 0;
    }
    if (ctx == 0 || msg == 0) {
        return 1;
    }
    if (ctx->computed != 0) {
        ctx->corrupted = 3;
        return 3;
    }
    if (ctx->corrupted != 0) {
        return ctx->corrupted;
    }
    while (len-- && ctx->corrupted == 0) {
        ctx->block[ctx->idx++] = *msg & 0xff;
        ctx->lenLow += 8;
        if (ctx->lenLow == 0) {
            ctx->lenHigh++;
            if (ctx->lenHigh == 0) {
                ctx->corrupted = 1;
            }
        }
        if (ctx->idx == 64) {
            GSSHA1ProcessMessageBlock(ctx);
        }
        msg++;
    }
    return 0;
}

#pragma thumb reset
