// cc: 2.0/sp2p3
#include <w26/md5.h>

#pragma thumb on

extern u8 data_0210d594[];

void func_0207b5cc(u8 *digest, Md5Ctx *ctx) {
    u8 bits[8];
    u32 idx;
    u32 padLen;
    func_0207be68(bits, ctx->bits, 8);
    idx = (ctx->bits[0] >> 3) & 0x3f;
    padLen = (idx < 56) ? (56 - idx) : (120 - idx);
    func_0207b554(ctx, data_0210d594, padLen);
    func_0207b554(ctx, bits, 8);
    func_0207be68(digest, ctx->state, 16);
    func_0207bed8(ctx, 0, sizeof(*ctx));
}

#pragma thumb reset
