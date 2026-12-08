#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

extern u8 data_0210eef4[];

void func_0209b370(u8 *digest, W33Md5 *ctx) {
    u8 bits[8];
    u32 idx;
    u32 pad;
    func_0209bc0c(bits, ctx->count, 8);
    idx = (ctx->count[0] >> 3) & 0x3f;
    pad = (idx < 56) ? (56 - idx) : (120 - idx);
    func_0209b2f8(ctx, data_0210eef4, pad);
    func_0209b2f8(ctx, bits, 8);
    func_0209bc0c(digest, ctx->state, 16);
    func_0209bc7c(ctx, 0, sizeof(*ctx));
}

#pragma thumb reset
