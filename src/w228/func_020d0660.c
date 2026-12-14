#include <nitro/types.h>
#include <w47/hash.h>

#pragma thumb on

extern u8 data_02113a84[];

void func_020d0660(W47_Md5Ctx *ctx, void *digest) {
    u64 bits = ctx->length << 3;
    u32 idx;
    u32 space;
    func_020d05cc(ctx, data_02113a84, 1);
    idx = (u32)(ctx->length & 0x3f);
    space = 64 - idx;
    if (space < 8) {
        func_020d5174(ctx->block + idx, 0, space);
        func_020d026c(ctx);
        idx = 0;
        space = 64;
    }
    if (space > 8) {
        func_020d5174(ctx->block + idx, 0, space - 8);
    }
    *(u64 *)(ctx->block + 56) = bits;
    func_020d026c(ctx);
    func_020d5208(ctx, digest, 16);
    func_020d5174(ctx, 0, sizeof(W47_Md5Ctx));
}

#pragma thumb reset
