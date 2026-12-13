#include <nitro/types.h>

#pragma thumb on

BOOL func_02018a50(s32 x)
{
    if (x == 0x12 || (x >= 0x14 && x < 0x21)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
