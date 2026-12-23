/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FrontEnd_GetHostGameInfo(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return ((s32)((u8 *)p0 + 0xc) + ((s32)p1 * 0x78));
    }
    return 0;
}

#pragma thumb reset
