#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

u32 func_020b53d8(u32 flags) {
    int en = func_020d83fc();
    W39Ctx *ctx = data_02121b7c.ctx;
    u32 mask = 0;
    u32 old = ctx->f12d4;
    if (ctx == 0) {
        func_020d8410(en);
        return mask;
    }
    if (flags & 0x8000) {
        mask |= 0x3ffe;
        if (!(flags & 0x3ffe)) {
            flags |= 0xa082;
        }
    }
    if (flags & 0x20000) {
        mask |= 0x10000;
    }
    if (flags & 0x80000) {
        mask |= 0x40000;
    }
    if (flags & 0x200000) {
        mask |= 0x100000;
    }
    if (flags & 0x800000) {
        mask |= 0x400000;
    }
    ctx->f12d4 = flags | (old & ~mask);
    func_020d8410(en);
    return old;
}

#pragma thumb reset
