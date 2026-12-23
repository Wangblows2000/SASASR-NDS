#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

u32 DWCi_GetMathRand32(u32);
u32 gt2AddressToString(u32, u16, u32);
s32 gt2CreateSocket(UnkCtx_02120454 *, u32, u32, u32, void *);
BOOL DWCi_HandleGT2Error_dwc_main(void);
void gt2Listen(u32, void *);
void gt2SetUnrecognizedMessageCallback(u32, void *);
void DWCi_GT2SocketErrorCallback(void);
void DWCi_GT2ConnectAttemptCallback(void);
void DWCi_GT2UnrecognizedMessageCallback(void);

s32 DWCi_GT2Startup(void) {
    s32 r;
    UnkCtx_02120454 *q;
    u16 k;
    u32 h;
    if (sWork_dwc_main.p->unk0 != 0) {
        return 0;
    }
    k = DWCi_GetMathRand32(0x4000) + 0xc000;
    q = sWork_dwc_main.p;
    h = gt2AddressToString(0, k, 0);
    r = gt2CreateSocket(sWork_dwc_main.p, h, q->unk14, q->unk18, DWCi_GT2SocketErrorCallback);
    if (DWCi_HandleGT2Error_dwc_main()) {
        return r;
    }
    gt2Listen(sWork_dwc_main.p->unk0, DWCi_GT2ConnectAttemptCallback);
    gt2SetUnrecognizedMessageCallback(sWork_dwc_main.p->unk0, DWCi_GT2UnrecognizedMessageCallback);
    return r;
}

#pragma thumb reset
