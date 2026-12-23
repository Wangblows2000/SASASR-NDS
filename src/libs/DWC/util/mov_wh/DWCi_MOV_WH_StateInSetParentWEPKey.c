#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void DWCi_MOV_WH_StateOutSetParentWEPKey(void *arg);
extern s32 WM_SetWEPKey(void (*cb)(void *), void *a, void *b);

BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void) {
    void *a;
    s32 r;
    DWCi_MOV_WH_ChangeSysState(3);
    a = sState_mov_wh.ctx->f13ac(sState_mov_wh.ctx->f13c0, sState_mov_wh.ctx);
    r = WM_SetWEPKey(DWCi_MOV_WH_StateOutSetParentWEPKey, a, sState_mov_wh.ctx->f13c0);
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
