/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GameData_GetCurrentLicenseIndex(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0x1484);
}

#pragma thumb reset
