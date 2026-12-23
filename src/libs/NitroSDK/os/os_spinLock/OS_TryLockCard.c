/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_AllocateCardBus();
s32 OS_TryLockByWord();

void OS_TryLockCard(s32 p0) {
    OS_TryLockByWord(p0, 0x2ffffe0, (u32)OSi_AllocateCardBus);
}

#pragma thumb reset
