/* paramclone of GameData_GetCurrentLicenseIndex (src/auto/GameData_GetCurrentLicenseIndex.c); immediates and relocations remapped. */
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Racer_UsesSurfaceGravity(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0xb61);
}

#pragma thumb reset
