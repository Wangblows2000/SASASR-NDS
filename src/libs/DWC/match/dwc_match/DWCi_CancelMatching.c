/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_CanCancelMatching();
s32 DWCi_DoCancelMatching();
s32 DWCi_GetMatchCnt();

s32 DWCi_CancelMatching(void) {
    s32 t0 = DWCi_CanCancelMatching();
    s32 v1;
    if (t0 != 0) {
        DWCi_DoCancelMatching();
        v1 = 1;
    } else {
        DWCi_GetMatchCnt();
        v1 = 0;
    }
    s32 t2 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t2 + 0x7b5) = 0;
    return v1;
}

#pragma thumb reset
