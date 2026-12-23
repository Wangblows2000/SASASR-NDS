#include <nitro/types.h>
#include "w195/cw_except.h"

#pragma thumb on

u32 Exception_PopStackFrame(ExcContext *ctx) {
    u32 skip = 0x10;
    u32 size = ctx->frameSize;
    u32 *p;
    int i;

    if (ctx->hasFrame == 0) {
        skip = 0;
    }
    p = (u32 *)(ctx->frame + size - skip);
    for (i = 15; i >= 0; i--) {
        if (ctx->regMask & (1 << i)) {
            p--;
            ctx->regs[i] = *p;
        }
    }
    ctx->sp = ctx->frame + size;
    return ctx->regs[14];
}

#pragma thumb reset
