/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_FreeCardBus();
s32 OS_UnlockByWord();

void OS_UnlockCard(s32 p0) {
    OS_UnlockByWord(p0, 0x2ffffe0, (u32)OSi_FreeCardBus);
}

#pragma thumb reset
