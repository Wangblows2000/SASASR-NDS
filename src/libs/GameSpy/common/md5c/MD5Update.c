#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

void MD5Update(W33Md5 *ctx, const u8 *in, u32 len) {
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
        MD5_memcpy(&ctx->buffer[idx], in, part);
        MD5Transform(ctx, ctx->buffer);
        for (i = part; i + 63 < len; i += 64) {
            MD5Transform(ctx, &in[i]);
        }
        idx = 0;
    } else {
        i = 0;
    }
    MD5_memcpy(&ctx->buffer[idx], &in[i], len - i);
}

#pragma thumb reset
