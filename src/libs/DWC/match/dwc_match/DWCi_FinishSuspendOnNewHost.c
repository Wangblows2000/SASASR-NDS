#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);
u32 DWC_GetAIDBitmap(void);
void DWCi_CallSuspendCallback(s32 x);

void DWCi_FinishSuspendOnNewHost(void) {
    if (DWCi_GetMatchCnt()->unk2C != 0xff) {
        if (DWCi_GetMatchCnt()->unk2C == 1) {
            DWCi_GetMatchCnt()->unk1C = DWC_GetAIDBitmap();
        } else {
            DWCi_GetMatchCnt()->unk1C = 0;
        }
        DWCi_CallSuspendCallback(0);
    }
}

#pragma thumb reset
