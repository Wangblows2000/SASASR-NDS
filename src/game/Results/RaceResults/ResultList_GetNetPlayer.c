/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ResultList_GetNetPlayer(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x20);
    }
    return 0;
}

#pragma thumb reset
