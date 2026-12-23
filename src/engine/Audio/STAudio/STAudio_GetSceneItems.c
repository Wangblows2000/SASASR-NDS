/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnsSramMemory[];

s32 STAudio_GetSceneItems(void) {
    s32 t0 = *(u32 *)((u8 *)sOwnsSramMemory + 0x4);
    if (t0 == 0) {
        return 0;
    }
    return (t0 + 0x60);
}

#pragma thumb reset
