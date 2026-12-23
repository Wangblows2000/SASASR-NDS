/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_IsPlayerActive(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)4) {
        return 0;
    }
    return *(u8 *)(*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) + 0xc1);
}

#pragma thumb reset
