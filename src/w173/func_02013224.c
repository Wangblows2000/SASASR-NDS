#include <nitro/types.h>

#pragma thumb on

BOOL func_02013224(u8 *o, s32 i)
{
    if (i < 0x18) {
        if ((u8)((o[0x4a + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
