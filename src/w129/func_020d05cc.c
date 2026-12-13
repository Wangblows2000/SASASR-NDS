#include <nitro/types.h>
#include <w47/hash.h>

#pragma thumb on

void func_020d05cc(W47_Md5Ctx *ctx, const void *data, u32 len) {
    u32 idx;
    u32 space;
    s32 n;
    const u8 *p;
    idx = (u32)ctx->length & 0x3f;
    ctx->length += len;
    space = 64 - idx;
    if (space > len) {
        if (len != 0) {
            func_020d5208(data, ctx->block + idx, len);
        }
        return;
    }
    func_020d5208(data, ctx->block + idx, space);
    func_020d026c(ctx);
    p = (const u8 *)data + space;
    len -= space;
    for (n = (s32)(len >> 6); n > 0; n--) {
        func_020d5208(p, ctx->block, 64);
        p += 64;
        func_020d026c(ctx);
    }
    if (len & 0x3f) {
        func_020d5208(p, ctx->block, len & 0x3f);
    }
}

#pragma thumb reset
