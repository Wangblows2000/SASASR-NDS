#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

void func_02091b08(s32 state);
void func_02094008(void);

void func_02091d10(s32 a, s32 b, s32 c, s32 d, s32 e) {
    W32Ctx *ctx;
    if (a == 0 && b != 0) {
        if (data_02120454.p->unk96C == 0) {
            func_02091b08(3);
            func_02094008();
        }
    } else if (a == 0) {
        func_02091b08(5);
    }
    ctx = data_02120454.p;
    if (ctx->unkB05 == 0) {
        ctx->cb(a, b, c, d, e, ctx->cbArg);
    }
    if (a != 0 && data_02120454.p != NULL && (u32)(data_02120454.p->state - 4) <= 1) {
        func_02091b08(3);
    }
}

#pragma thumb reset
