#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);
void qr2_send_statechanged(u32 x);

void DWCi_CallSuspendCallback(s32 x) {
    if (DWCi_GetMatchCnt()->unk34) {
        DWCi_GetMatchCnt()->unk34(x, DWCi_GetMatchCnt()->unk2C, DWCi_GetMatchCnt()->unk38);
    }
    if (x == 0) {
        qr2_send_statechanged(DWCi_GetMatchCnt()->unk10);
    }
    DWCi_GetMatchCnt()->unk2C = 0xff;
    DWCi_GetMatchCnt()->unk48 = 0;
}

#pragma thumb reset
