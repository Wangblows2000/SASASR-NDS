/* paramclone of Racer_GetHealth (src/auto/Racer_GetHealth.c); immediates and relocations remapped. */
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_GetDriveState(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x814);
}

#pragma thumb reset
