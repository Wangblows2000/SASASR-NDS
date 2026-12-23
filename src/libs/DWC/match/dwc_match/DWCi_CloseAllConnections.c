/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 gt2CloseAllConnectionsHard();

void DWCi_CloseAllConnections(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x629) = 1;
    s32 t1 = DWCi_GetMatchCnt(t0, 1);
    gt2CloseAllConnectionsHard(*(u32 *)*(u32 *)((u8 *)t1 + 0x4));
    s32 t2 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
}

#pragma thumb reset
