#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWC_IsServerMyself(void);
BOOL DWCi_IsFullmeshTopology(void);
void DWCi_SetMatchStatus(s32 a);
s32 DWCi_StartNatNegotiation(s32 a, u32 id, void *p);
s32 DWCi_HandleNNError(s32 res);

void DWCi_QR2NatnegCallback(u32 id) {
    W32Obj *o;
    if (!DWC_IsServerMyself() && DWCi_GetMatchCnt()->unk57C.unk0 != 0) {
        return;
    }
    if (DWCi_GetMatchCnt()->unk61C == 1) {
        if (!DWCi_IsFullmeshTopology()) {
            return;
        }
        DWCi_SetMatchStatus(5);
    } else if (DWCi_GetMatchCnt()->unk61C != 5 && DWCi_GetMatchCnt()->unk61C != 0xe) {
        return;
    }
    if (id == DWCi_GetMatchCnt()->unk5FC) {
        DWCi_GetMatchCnt()->unk5F8++;
    } else {
        DWCi_GetMatchCnt()->unk5F8 = 0;
        DWCi_GetMatchCnt()->unk5FC = id;
    }
    o = DWCi_GetMatchCnt();
    o->unk600 = 0;
    o->unk604 = 0;
    if (DWCi_HandleNNError(DWCi_StartNatNegotiation(1, id, &DWCi_GetMatchCnt()->unk554)) == 0) {
        DWCi_GetMatchCnt()->unk6D8 = 0xff;
    }
}

#pragma thumb reset
