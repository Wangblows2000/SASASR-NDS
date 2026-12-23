/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

void DWCi_SetMatchProfileId(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t0 + 0x678) = p0;
}

#pragma thumb reset
