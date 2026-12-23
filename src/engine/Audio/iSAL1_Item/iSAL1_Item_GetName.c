/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Item_GetName(s32 p0) {
    return (s32)((u8 *)p0 + 0x4);
}

#pragma thumb reset
