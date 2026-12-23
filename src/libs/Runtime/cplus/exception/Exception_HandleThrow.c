#include <nitro/types.h>
#include "w195/cw_except.h"

typedef struct ExcAction {
    u32 target;
    u32 offset;
    u32 frameOfs;
    s32 adjust;
} ExcAction;

void Exception_FindRecord(u32 pc, ExcInfo *info);
void _ZSt9terminatev(void);
void Exception_ReadFrameInfo(ExcContext *ctx, ExcInfo *info);
u32 Exception_FindActiveCatch(ExcContext *ctx, ExcInfo *info);
const u8 *Exception_FindCatchBlock(ExcContext *ctx, ExcInfo *info, ExcAction *act);
const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);
const u8 *Exception_DecodeSigned(const u8 *p, s32 *out);
void Exception_UnwindStack(ExcContext *ctx, ExcInfo *info, const u8 *p);
void Exception_InitCatchInfo(ExcContext *ctx, s32 ofs, u32 target);
void Exception_JumpToHandler(ExcContext *ctx, ExcInfo *info, u32 addr);

#pragma thumb on

void Exception_HandleThrow(ExcContext *ctx) {
    ExcInfo info;
    ExcAction act;
    const u8 *p;
    u32 r;

    Exception_FindRecord(ctx->retAddr, &info);
    if (info.info == 0) {
        _ZSt9terminatev();
    }
    Exception_ReadFrameInfo(ctx, &info);
    if (ctx->unk0 != 0) {
        ctx->unkC = 0;
    } else {
        r = Exception_FindActiveCatch(ctx, &info);
        ctx->unkC = r;
        if (r == 0) {
            _ZSt9terminatev();
        }
    }
    p = Exception_FindCatchBlock(ctx, &info, &act);
    act.offset = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
    Exception_DecodeSigned(Exception_DecodeUnsigned(p + 5, &act.frameOfs), &act.adjust);
    Exception_UnwindStack(ctx, &info, p);
    Exception_InitCatchInfo(ctx, act.adjust, act.target);
    Exception_JumpToHandler(ctx, &info, info.start + act.frameOfs);
}

#pragma thumb reset
