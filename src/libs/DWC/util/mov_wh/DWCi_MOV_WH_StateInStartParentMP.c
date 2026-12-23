#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void DWCi_MOV_WH_StateOutStartParentMP(void *arg);
extern s32 WM_StartMP(void (*cb)(void *), void *a, u16 b, void *c, u16 d, s32 e);

BOOL DWCi_MOV_WH_StateInStartParentMP(void) {
    s32 r;
    UnkCtx_02120380 *c;
    if ((u32)(sState_mov_wh.ctx->state - 4) <= 2) {
        return TRUE;
    }
    DWCi_MOV_WH_ChangeSysState(4);
    c = sState_mov_wh.ctx;
    r = WM_StartMP(DWCi_MOV_WH_StateOutStartParentMP, c->f1060, (u16)c->f12a4, c->bssDesc, (u16)c->f12a0, 1);
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
