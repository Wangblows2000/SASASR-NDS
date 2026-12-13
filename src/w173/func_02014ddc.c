#include <nitro/types.h>

#pragma thumb on

BOOL func_02014ddc(u8 *o, s32 i)
{
    if ((u8)((o[0x56 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
