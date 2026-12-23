#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_SendMatchCommand(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
void DWCi_ClearNewNodeInfo(void);

s32 DWCi_SendCancelToReservedClient(void) {
    u32 tmp = 0;
    s32 r = 0;
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    if (DWCi_GetMatchCnt()->unk18 != 0 && DWCi_GetMatchCnt()->unk5DC != 0 &&
        DWCi_GetMatchCnt()->unk5DC != DWCi_GetMatchCnt()->unk678) {
        a = DWCi_GetMatchCnt();
        b = DWCi_GetMatchCnt();
        c = DWCi_GetMatchCnt();
        r = DWCi_SendMatchCommand(0xc, a->unk5DC, b->unk558, c->unk560, &tmp, 1);
        DWCi_GetMatchCnt()->unk18 = 0;
        DWCi_GetMatchCnt()->unk5DC = 0;
        DWCi_ClearNewNodeInfo();
    }
    return r;
}

#pragma thumb reset
