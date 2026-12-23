#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_SetMatchGPStatus(s32 a);
BOOL DWCi_HandleGPError_dwc_match(void);
void DWCi_CloseMatching(void);
s32 DWCi_GetFriendListIndex(void *p);

void DWCi_FinishCancelMatching(void) {
    W32Obj *ctx;
    s32 e = 1;
    s32 f;
    s32 r;
    DWCi_SetMatchGPStatus(1);
    if (DWCi_HandleGPError_dwc_match()) {
        return;
    }
    DWCi_CloseMatching();
    if (DWCi_GetMatchCnt()->unk680 == NULL && DWCi_GetMatchCnt()->unk14 != 2) {
        e = 0;
    }
    f = DWCi_GetMatchCnt()->unk680 == NULL;
    ctx = DWCi_GetMatchCnt();
    r = DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->unk680);
    ctx->cb(0, 1, f, e, r, DWCi_GetMatchCnt()->cbArg);
    DWCi_GetMatchCnt()->unk62A = 0;
}

#pragma thumb reset
