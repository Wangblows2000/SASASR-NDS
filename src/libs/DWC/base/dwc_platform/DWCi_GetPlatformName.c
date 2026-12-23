/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210d3e8[];

s32 DWCi_GetPlatformName(void) {
    return (s32)data_0210d3e8;
}

#pragma thumb reset
