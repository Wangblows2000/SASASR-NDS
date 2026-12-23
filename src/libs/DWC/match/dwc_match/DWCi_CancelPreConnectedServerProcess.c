#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_StartHostCancel(s32 a, s32 mode);

void DWCi_CancelPreConnectedServerProcess(s32 a) {
    s32 mode = 2;
    if ((DWCi_GetMatchCnt()->unk15 == 0 || DWCi_GetMatchCnt()->unk15 == 1) && DWCi_GetMatchCnt()->unkD == 0) {
        mode = 1;
    }
    DWCi_StartHostCancel(a, mode);
}

#pragma thumb reset
