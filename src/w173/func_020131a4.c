#include <nitro/types.h>

#pragma thumb on

BOOL func_020131a4(u8 *o, s32 i)
{
    if (i < 6) {
        if (o[i] & 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
