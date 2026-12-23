#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void *ServerBrowserNew(u32 a, u32 b, u32 c, s32 d, s32 e, s32 f, s32 g, void *cb, s32 h);
void DWCi_SBCallback(void);
s32 DWCi_HandleSBError(s32 res);
void DWCi_SetMatchStatus(s32 a);
void DWCi_SendResvCommand(u32 a, s32 b);
BOOL DWCi_HandleMatchCommandError(void);

void DWCi_StartReservation(void) {
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    W32Obj *d;
    DWCi_GetMatchCnt()->unk14 = 3;
    if (DWCi_GetMatchCnt()->unk5E0 == NULL) {
        a = DWCi_GetMatchCnt();
        b = DWCi_GetMatchCnt();
        c = DWCi_GetMatchCnt();
        d = DWCi_GetMatchCnt();
        a->unk5E0 = ServerBrowserNew(b->unk684, c->unk684, d->unk688, 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    if (DWCi_GetMatchCnt()->unk5E0 == NULL && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchStatus(3);
    DWCi_SendResvCommand(DWCi_GetMatchCnt()->unk554, 0);
    if (DWCi_HandleMatchCommandError()) {
        return;
    }
}

#pragma thumb reset
