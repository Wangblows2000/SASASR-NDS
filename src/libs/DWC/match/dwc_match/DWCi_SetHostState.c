/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMatchState_dwc_match[];
s32 DWCi_GetMatchCnt();
s32 qr2_send_statechanged();

void DWCi_SetHostState(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sMatchState_dwc_match + 0x4);
    *(u8 *)((u8 *)t0 + 0x16) = p0;
    s32 t1 = DWCi_GetMatchCnt(p0, t0);
    s32 t2 = *(u32 *)((u8 *)t1 + 0x10);
    if (t2 != 0) {
        s32 t3 = DWCi_GetMatchCnt(t2);
        qr2_send_statechanged(*(u32 *)((u8 *)t3 + 0x10));
    }
}

#pragma thumb reset
