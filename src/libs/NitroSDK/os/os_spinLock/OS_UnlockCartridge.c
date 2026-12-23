/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_FreeCartridgeBus();
s32 OSi_DoUnlockByWord();

void OS_UnlockCartridge(s32 p0) {
    OSi_DoUnlockByWord(p0, 0x2ffffe8, (u32)OSi_FreeCartridgeBus, 1);
}

#pragma thumb reset
