#include <nitro/types.h>

#pragma thumb on
BOOL func_020368e8(u8 *p)
{
    if (*(s32 *)(p + 0x85c) > *(s32 *)(p + 0x720))
        return TRUE;
    return FALSE;
}
#pragma thumb reset
