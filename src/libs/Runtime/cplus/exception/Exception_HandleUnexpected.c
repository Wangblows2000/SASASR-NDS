// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>
#include "w195/cw_except.h"

typedef struct UnkSpec_020ea074 {
    u32 count;
    u32 offset;     /* handler offset from the function start */
    u32 frameOfs;
    s32 unkC;
} UnkSpec_020ea074;

typedef struct UnkCatch_020ea074 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    const u8 *action;
} UnkCatch_020ea074;

void Exception_UnwindStack(ExcContext *ctx, ExcInfo *info, const u8 *p);
void Exception_JumpToHandler(ExcContext *ctx, ExcInfo *info, u32 addr);

#pragma exceptions on
#pragma thumb on

void Exception_HandleUnexpected(ExcContext *ctx, ExcInfo *info, UnkSpec_020ea074 *spec, const u8 *p) {
#pragma exception_terminate
    UnkCatch_020ea074 *c;

    Exception_UnwindStack(ctx, info, p);
    c = (UnkCatch_020ea074 *)(ctx->frame + spec->frameOfs);
    c->f0 = ctx->unk4;
    c->f4 = ctx->unk0;
    c->f8 = ctx->unk8;
    c->action = p;
    Exception_JumpToHandler(ctx, info, info->start + spec->offset);
}

#pragma thumb reset
#pragma exceptions reset
