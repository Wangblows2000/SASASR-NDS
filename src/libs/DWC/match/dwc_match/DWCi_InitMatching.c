#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_InitMatchParam(s32 a);

void DWCi_InitMatching(u8 a, u8 b, W32ConnCb cb, u32 arg) {
    DWCi_InitMatchParam(0);
    DWCi_GetMatchCnt()->unk14 = a;
    DWCi_GetMatchCnt()->unk17 = b;
    DWCi_GetMatchCnt()->cb = cb;
    DWCi_GetMatchCnt()->cbArg = arg;
    DWCi_GetMatchCnt()->unk5F9 = 0;
    DWCi_GetMatchCnt()->unk2C = 0xff;
    DWCi_GetMatchCnt()->unk30 = 0;
    DWCi_GetMatchCnt()->unk16 = 0;
    DWCi_GetMatchCnt()->unk7A8 = 1;
    DWCi_GetMatchCnt()->unk7AC = 0;
    DWCi_GetMatchCnt()->unk17 = b;
    DWCi_GetMatchCnt()->unk1C = 0;
    DWCi_GetMatchCnt()->unk28 = 0;
    {
        W32Obj *o = DWCi_GetMatchCnt();
        o->unk20 = 0;
        o->unk24 = 0;
    }
    DWCi_GetMatchCnt()->unk48 = 0;
    DWCi_GetMatchCnt()->unk7C4 = 1;
    {
        W32Obj *o = DWCi_GetMatchCnt();
        o->unk7CC = 0;
        o->unk7D0 = 0;
    }
    DWCi_GetMatchCnt()->unk634 = 0;
}

#pragma thumb reset
