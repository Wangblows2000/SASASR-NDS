#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

void DWCi_ChangeState(s32 state);
void DWCi_ClearHostedGroup(void);

void DWCi_MatchedCallback(s32 a, s32 b, s32 c, s32 d, s32 e) {
    W32Ctx *ctx;
    if (a == 0 && b != 0) {
        if (sWork_dwc_main.p->unk96C == 0) {
            DWCi_ChangeState(3);
            DWCi_ClearHostedGroup();
        }
    } else if (a == 0) {
        DWCi_ChangeState(5);
    }
    ctx = sWork_dwc_main.p;
    if (ctx->unkB05 == 0) {
        ctx->cb(a, b, c, d, e, ctx->cbArg);
    }
    if (a != 0 && sWork_dwc_main.p != NULL && (u32)(sWork_dwc_main.p->state - 4) <= 1) {
        DWCi_ChangeState(3);
    }
}

#pragma thumb reset
