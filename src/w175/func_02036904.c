#include <nitro/types.h>

#pragma thumb on
BOOL func_02036904(u8 *p)
{
    if (*(s32 *)(p + 0x85c) > *(s32 *)(p + 0x724))
        return TRUE;
    return FALSE;
}
#pragma thumb reset
