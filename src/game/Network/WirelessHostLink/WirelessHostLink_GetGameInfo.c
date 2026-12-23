/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WirelessHostLink_GetGameInfo(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x31c8);
}

#pragma thumb reset
