#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u32 unk4;
    u32 unk8;
} UnkStruct_02094e1c;

s32 gt2AddressToString(u32 a, s32 b, s32 c);
void ServerBrowserSendNatNegotiateCookieToServer(void *p, s32 a, u16 b, u32 c);
BOOL DWCi_HandleSBError(void);
s32 gt2GetSocketSOCKET(u32 a);
s32 NNBeginNegotiationWithSocket(s32 a, u32 b, u8 c, void *d, void *e, UnkStruct_02094e1c *f);
void DWCi_NNProgressCallback(void);
void DWCi_NNCompletedCallback(void);

s32 DWCi_DoNatNegotiationAsync(UnkStruct_02094e1c *p) {
    s32 i;
    s32 r;
    W32Obj *o;
    if (p->unk0 == 0) {
        o = DWCi_GetMatchCnt();
        ServerBrowserSendNatNegotiateCookieToServer(o->unk5E0, gt2AddressToString(p->unk4, 0, 0), p->unk2, p->unk8);
        if (DWCi_HandleSBError()) {
            return 2;
        }
    }
    for (i = 0; i < 1; i++) {
        r = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->unk4), p->unk8, p->unk0,
                          DWCi_NNProgressCallback, DWCi_NNCompletedCallback, p);
        if (r == 0 || r != 3) {
            break;
        }
    }
    return r;
}

#pragma thumb reset
