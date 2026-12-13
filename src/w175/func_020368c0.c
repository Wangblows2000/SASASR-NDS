#include <nitro/types.h>

extern s32 data_021078b8;

#pragma thumb on
BOOL func_020368c0(u8 *p)
{
    if (*(s32 *)(p + 0x8c4) > data_021078b8)
        return TRUE;
    return FALSE;
}
#pragma thumb reset
