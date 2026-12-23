/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WM_GetLinkLevel();

s32 WirelessHostLink_GetLinkLevel(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x31d6);
    if (t0 != 0) {
        s32 t1 = WM_GetLinkLevel(t0, 0x31d6);
        return t1;
    }
    return 0;
}

#pragma thumb reset
