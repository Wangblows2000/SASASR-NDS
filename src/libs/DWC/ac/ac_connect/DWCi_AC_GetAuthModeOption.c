/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetAuthModeOption(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xd0b) << 0x1c) >> 0x1e) == 1) {
        return 0xc0000;
    }
    return 0x80000;
}

#pragma thumb reset
