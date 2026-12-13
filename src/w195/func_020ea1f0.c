#include <nitro/types.h>
#include "w195/cw_except.h"

typedef struct ExcAction {
    u32 target;
    u32 offset;
    u32 frameOfs;
    s32 adjust;
} ExcAction;

void func_020e9718(u32 pc, ExcInfo *info);
void func_020ea2f4(void);
void func_020ea5f8(ExcContext *ctx, ExcInfo *info);
u32 func_020e9f6c(ExcContext *ctx, ExcInfo *info);
const u8 *func_020ea0a8(ExcContext *ctx, ExcInfo *info, ExcAction *act);
const u8 *func_020e9684(const u8 *p, u32 *out);
const u8 *func_020e9624(const u8 *p, s32 *out);
void func_020e9980(ExcContext *ctx, ExcInfo *info, const u8 *p);
void func_020ea1b8(ExcContext *ctx, s32 ofs, u32 target);
void func_020ea6b8(ExcContext *ctx, ExcInfo *info, u32 addr);

#pragma thumb on

void func_020ea1f0(ExcContext *ctx) {
    ExcInfo info;
    ExcAction act;
    const u8 *p;
    u32 r;

    func_020e9718(ctx->retAddr, &info);
    if (info.info == 0) {
        func_020ea2f4();
    }
    func_020ea5f8(ctx, &info);
    if (ctx->unk0 != 0) {
        ctx->unkC = 0;
    } else {
        r = func_020e9f6c(ctx, &info);
        ctx->unkC = r;
        if (r == 0) {
            func_020ea2f4();
        }
    }
    p = func_020ea0a8(ctx, &info, &act);
    act.offset = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
    func_020e9624(func_020e9684(p + 5, &act.frameOfs), &act.adjust);
    func_020e9980(ctx, &info, p);
    func_020ea1b8(ctx, act.adjust, act.target);
    func_020ea6b8(ctx, &info, info.start + act.frameOfs);
}

#pragma thumb reset
