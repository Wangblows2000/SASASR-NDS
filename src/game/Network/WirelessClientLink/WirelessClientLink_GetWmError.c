/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WirelessClientLink_GetWmError(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x31a8);
}

#pragma thumb reset
