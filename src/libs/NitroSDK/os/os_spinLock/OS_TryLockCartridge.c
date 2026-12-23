/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_AllocateCartridgeBus();
s32 OSi_DoTryLockByWord();

void OS_TryLockCartridge(s32 p0) {
    OSi_DoTryLockByWord(p0, 0x2ffffe8, (u32)OSi_AllocateCartridgeBus, 1);
}

#pragma thumb reset
