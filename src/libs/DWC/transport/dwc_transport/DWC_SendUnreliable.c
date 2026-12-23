/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_IsError();
s32 DWC_IsValidAID();
s32 DWC_GetMyAID();
s32 DWCi_SendUnreliable();
extern u8 sTransWork_dwc_transport[];

s32 DWC_SendUnreliable(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_IsError();
    if (t0 != 0) {
        return 0;
    }
    s32 t1 = DWC_IsValidAID(p0);
    if (t1 == 0) {
        return 0;
    }
    if ((s32)p2 > 0x5b6) {
        return 0;
    }
    s32 t2 = DWC_GetMyAID(0x5b6);
    DWCi_SendUnreliable(t2, p0, p1, p2, 1);
    s32 t3 = *(u32 *)sTransWork_dwc_transport;
    s32 t4 = *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x700);
    if (t4 != 0) {
        ((s32 (*)())t4)(p2, p0, *(u32 *)((u8 *)t3 + 0x710), t4);
    }
    return 1;
}

#pragma thumb reset
