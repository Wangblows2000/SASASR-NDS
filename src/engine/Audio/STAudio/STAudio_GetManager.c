/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnsSramMemory[];

s32 STAudio_GetManager(void) {
    return *(u32 *)((u8 *)sOwnsSramMemory + 0x4);
}

#pragma thumb reset
