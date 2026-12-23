/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

void DWCi_QR2PublicAddrCallback(s32 p0, s32 p1) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t0 + 0x5d8) = p0;
    s32 t1 = DWCi_GetMatchCnt();
    *(u16 *)((u8 *)t1 + 0x5d4) = p1;
}

#pragma thumb reset
