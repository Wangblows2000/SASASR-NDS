#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u32 DWCi_GetNewGroupId(void);
W32Peer *DWCi_NodeInfoList_GetSelf(void);
void DWCi_SetMatchStatus(s32 a);
void DWCi_SetHostState(s32 a);
s32 DWCi_SetMatchGPStatus(s32 a);
s32 DWCi_HandleGPError_dwc_match(s32 res);

void DWCi_ChangeToServer(BOOL flag) {
    s32 st;
    if (flag) {
        W32Obj *o = DWCi_GetMatchCnt();
        o->unk790 = DWCi_GetNewGroupId();
        DWCi_NodeInfoList_GetSelf()->unk16 = 0;
        DWCi_GetMatchCnt()->unk7C4 = 1;
    }
    DWCi_GetMatchCnt()->unk14 = 2;
    DWCi_SetMatchStatus(0xd);
    DWCi_SetHostState(2);
    DWCi_GetMatchCnt()->unk5DC = 0;
    DWCi_GetMatchCnt()->unk18 = 0;
    if (DWCi_GetMatchCnt()->unk15 == 0) {
        st = 3;
    } else if (DWCi_GetMatchCnt()->unk15 == 1) {
        st = 4;
    } else {
        st = 6;
    }
    if (DWCi_GetMatchCnt()->unk15 == 3) {
        DWCi_GetMatchCnt()->unk15 = 2;
    }
    DWCi_HandleGPError_dwc_match(DWCi_SetMatchGPStatus(st));
    DWCi_GetMatchCnt()->unk67C = 0;
}

#pragma thumb reset
