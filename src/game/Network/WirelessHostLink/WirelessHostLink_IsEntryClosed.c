/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WirelessHostLink_IsEntryClosed(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x31d3) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
