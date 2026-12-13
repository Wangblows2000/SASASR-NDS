#include <nitro/types.h>

#pragma thumb on
BOOL func_0201187c(u8 *p)
{
    BOOL r = TRUE;
    s32 v = *(s32 *)(*(u8 **)(p + 0x764) + 0x114);
    if (v != 0 && v != 3)
        r = FALSE;
    return !r;
}
#pragma thumb reset
