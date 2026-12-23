/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetPowerModeOption(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xd0b) << 0x1e) >> 0x1e) == 1) {
        return 0x30000;
    }
    return 0x20000;
}

#pragma thumb reset
