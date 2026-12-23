/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_DoUnlockByWord();

void OS_UnlockByWord(s32 p0, s32 p1, s32 p2) {
    OSi_DoUnlockByWord(p0, p1, p2, 0);
}

#pragma thumb reset
