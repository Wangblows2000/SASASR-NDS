#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

u32 WCM_UpdateOption(u32 flags) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = wcmw.ctx;
    u32 mask = 0;
    u32 old = ctx->f12d4;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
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
    OS_RestoreInterrupts(en);
    return old;
}

#pragma thumb reset
