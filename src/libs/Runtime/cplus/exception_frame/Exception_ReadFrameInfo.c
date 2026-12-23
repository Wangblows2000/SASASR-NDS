#include <nitro/types.h>
#include "w195/cw_except.h"

const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);

#pragma thumb on

void Exception_ReadFrameInfo(ExcContext *ctx, ExcInfo *info) {
    const u8 *p = (const u8 *)info->info;
    u32 flags = p[0];
    u32 args = flags & 0x40;
    u32 r7;

    ctx->hasArgs = args ? 1 : 0;
    ctx->hasFrame = (flags & 0x20) ? 1 : 0;
    r7 = flags & 0x80;
    ctx->useR7 = r7 ? 1 : 0;
    ctx->regMask = p[1] << 4;
    ctx->regMask |= 0x4000;
    p = Exception_DecodeUnsigned(p + 2, &ctx->frameSize);
    if (args) {
        Exception_DecodeUnsigned(p, &ctx->argSize);
    }
    if (args) {
        if (r7) {
            ctx->frame = ctx->regs[7];
        } else {
            ctx->frame = ctx->regs[11];
        }
    } else {
        ctx->frame = ctx->sp;
    }
}

#pragma thumb reset
