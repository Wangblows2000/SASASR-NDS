/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetLink_GetType(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x3174);
}

#pragma thumb reset
