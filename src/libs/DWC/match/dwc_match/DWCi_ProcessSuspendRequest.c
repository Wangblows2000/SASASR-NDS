#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_InitSuspendRequest(u32 a, u32 b, u32 c);
s32 DWC_GetSuspendMatch(void);
void DWCi_CallSuspendCallback(s32 a);
void DWCi_SendSuspendRequest(u32 a);

BOOL DWCi_ProcessSuspendRequest(void) {
    W32Obj *x;
    W32Obj *y;
    W32Obj *z;
    u32 v;
    s32 r;
    if (DWCi_GetMatchCnt()->unk48 == 0) {
        return FALSE;
    }
    if (DWCi_GetMatchCnt()->unk44 != 0) {
        x = DWCi_GetMatchCnt();
        y = DWCi_GetMatchCnt();
        z = DWCi_GetMatchCnt();
        DWCi_InitSuspendRequest(x->unk2C, y->unk34, z->unk38);
        DWCi_GetMatchCnt()->unk44 = 0;
    }
    v = DWCi_GetMatchCnt()->unk2C;
    if (v == 0xff) {
        return FALSE;
    }
    r = DWC_GetSuspendMatch();
    if ((v != 0 && r != 0) || (v == 0 && r == 0)) {
        DWCi_CallSuspendCallback(0);
        return TRUE;
    }
    DWCi_SendSuspendRequest(v);
    return TRUE;
}

#pragma thumb reset
