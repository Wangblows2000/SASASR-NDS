/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_RestartFromCancel();

s32 DWCi_RestartAfterWaitClose(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x18) = 0;
    s32 t1 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t1 + 0x5dc) = 0;
    s32 t2 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
    DWCi_RestartFromCancel(1);
    return 0;
}

#pragma thumb reset
