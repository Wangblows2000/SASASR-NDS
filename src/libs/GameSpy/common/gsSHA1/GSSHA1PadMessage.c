#include <nitro/types.h>
#include "w34/sha1.h"

#pragma thumb on

void GSSHA1ProcessMessageBlock(W34Sha1 *ctx);

void GSSHA1PadMessage(W34Sha1 *ctx) {
    if (ctx->idx > 55) {
        ctx->block[ctx->idx++] = 0x80;
        while (ctx->idx < 64) {
            ctx->block[ctx->idx++] = 0;
        }
        GSSHA1ProcessMessageBlock(ctx);
        while (ctx->idx < 56) {
            ctx->block[ctx->idx++] = 0;
        }
    } else {
        ctx->block[ctx->idx++] = 0x80;
        while (ctx->idx < 56) {
            ctx->block[ctx->idx++] = 0;
        }
    }
    ctx->block[56] = ctx->lenHigh >> 24;
    ctx->block[57] = ctx->lenHigh >> 16;
    ctx->block[58] = ctx->lenHigh >> 8;
    ctx->block[59] = ctx->lenHigh;
    ctx->block[60] = ctx->lenLow >> 24;
    ctx->block[61] = ctx->lenLow >> 16;
    ctx->block[62] = ctx->lenLow >> 8;
    ctx->block[63] = ctx->lenLow;
    GSSHA1ProcessMessageBlock(ctx);
}

#pragma thumb reset
