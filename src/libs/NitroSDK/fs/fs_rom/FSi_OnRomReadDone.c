/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARD_IsPulledOut();
s32 FS_NotifyArchiveAsyncEnd();

void FSi_OnRomReadDone(s32 p0) {
    s32 t0 = CARD_IsPulledOut();
    s32 v1 = 5;
    if (t0 == 0) {
        v1 = 0;
    }
    FS_NotifyArchiveAsyncEnd(p0, v1);
}

#pragma thumb reset
