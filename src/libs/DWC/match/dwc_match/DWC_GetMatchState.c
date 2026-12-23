/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

s32 DWC_GetMatchState(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if (t0 != 0) {
        s32 t1 = DWCi_GetMatchCnt();
        return *(u32 *)((u8 *)t1 + 0x61c);
    }
    return 0;
}

#pragma thumb reset
