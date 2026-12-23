#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWCi_IsNewNodeInfoValid(void);
s32 DWCi_SendMatchCommand(s32 type, u32 a, u32 b, u16 c, s32 d, s32 e);

s32 DWCi_CancelReservation(void) {
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    s32 r;
    if (!DWCi_IsNewNodeInfoValid()) {
        return 0;
    }
    a = DWCi_GetMatchCnt();
    b = DWCi_GetMatchCnt();
    c = DWCi_GetMatchCnt();
    r = DWCi_SendMatchCommand(5, a->unk554, b->unk558, c->unk560, 0, 0);
    DWCi_GetMatchCnt()->unk67C = 0;
    return r;
}

#pragma thumb reset
