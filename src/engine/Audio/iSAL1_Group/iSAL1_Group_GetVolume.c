/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Group_GetVolume(s32 p0) {
    return ((u32)((*(u16 *)((u8 *)p0 + 0x6e) + *(u16 *)((u8 *)p0 + 0x84)) << 0x10) >> 0x10);
}

#pragma thumb reset
