#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

extern u8 data_0210e8c8[];
extern u8 data_0210e8f8[];
s32 WM_StepDataSharing(void *ctx, const void *send, void *recv);

BOOL DWCi_MOV_WH_StepDataSharing(const void *send) {
    s32 r = WM_StepDataSharing((u8 *)sState_mov_wh.f4 + 0x13e0, send, (u8 *)sState_mov_wh.f4 + 0x1c00);
    if (r == 7) {
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e8c8);
        }
        return FALSE;
    }
    if (r == 5) {
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e8f8);
        }
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    if (r != 0) {
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
