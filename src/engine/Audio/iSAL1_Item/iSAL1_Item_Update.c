/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Item_Update(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x2c) = (*(u32 *)((u8 *)p0 + 0x2c) + (s32)p1);
    return 0;
}

#pragma thumb reset
