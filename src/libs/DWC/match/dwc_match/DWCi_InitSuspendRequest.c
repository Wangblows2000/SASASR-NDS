#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u64 OS_GetTick(void);

void DWCi_InitSuspendRequest(u32 a, u32 b, u32 c) {
    W32Obj *o;
    u64 t;
    DWCi_GetMatchCnt()->unk30 = 0;
    DWCi_GetMatchCnt()->unk2C = a;
    DWCi_GetMatchCnt()->unk34 = b;
    DWCi_GetMatchCnt()->unk38 = c;
    o = DWCi_GetMatchCnt();
    o->unk20 = 0;
    o->unk24 = 0;
    t = OS_GetTick();
    *(u64 *)DWCi_GetMatchCnt()->unk3C = t;
    DWCi_GetMatchCnt()->unk48 = 1;
}

#pragma thumb reset
