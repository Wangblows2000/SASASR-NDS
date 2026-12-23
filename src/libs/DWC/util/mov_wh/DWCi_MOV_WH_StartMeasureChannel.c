#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void OS_GetMacAddress(void *mac);
extern s32 DWCi_MOV_WH_StateInMeasureChannel(u16 ch);

BOOL DWCi_MOV_WH_StartMeasureChannel(void) {
    u16 mac[3];
    s32 r;
    u32 v;
    OS_GetMacAddress(mac);
    v = *(volatile u32 *)0x02fffc3c;
    sState_mov_wh.ctx->rand = mac[2] + (mac[1] + (mac[0] + v));
    sState_mov_wh.ctx->rand = sState_mov_wh.ctx->rand * 0x10dcd + 0x3039;
    sState_mov_wh.ctx->f5c = 0;
    sState_mov_wh.ctx->f5e = 0x65;
    DWCi_MOV_WH_ChangeSysState(3);
    r = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (r == 0x18) {
        DWCi_MOV_WH_SetError(0x18);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
