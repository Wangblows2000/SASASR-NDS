#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern u16 WM_GetAllowedChannel(void);
extern void DWCi_MOV_WH_StateOutMeasureChannel(void *arg);
extern s32 DWCi_MOV_WH_MeasureChannel(void (*cb)(void *), u16 ch);

u16 DWCi_MOV_WH_StateInMeasureChannel(u16 ch) {
    u16 allowed = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        DWCi_MOV_WH_SetError(3);
        DWCi_MOV_WH_ChangeSysState(9);
        return 3;
    }
    if (allowed == 0) {
        DWCi_MOV_WH_SetError(0x16);
        DWCi_MOV_WH_ChangeSysState(9);
        return 0x18;
    }
    while (!((1 << (ch - 1)) & allowed)) {
        ch++;
        if (ch > 16) {
            return 0x18;
        }
    }
    return DWCi_MOV_WH_MeasureChannel(DWCi_MOV_WH_StateOutMeasureChannel, ch);
}

#pragma thumb reset
