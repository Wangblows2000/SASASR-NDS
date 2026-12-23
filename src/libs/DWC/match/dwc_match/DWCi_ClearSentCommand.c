/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

void DWCi_ClearSentCommand(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x6d8) = 0xff;
    s32 t1 = DWCi_GetMatchCnt(t0, 0xff);
    *(u8 *)((u8 *)t1 + 0x6d9) = 0;
}

#pragma thumb reset
