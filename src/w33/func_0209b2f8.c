#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

void func_0209b2f8(W33Md5 *ctx, const u8 *in, u32 len) {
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
        func_0209bc74(&ctx->buffer[idx], in, part);
        func_0209b3c4(ctx, ctx->buffer);
        for (i = part; i + 63 < len; i += 64) {
            func_0209b3c4(ctx, &in[i]);
        }
        idx = 0;
    } else {
        i = 0;
    }
    func_0209bc74(&ctx->buffer[idx], &in[i], len - i);
}

#pragma thumb reset
