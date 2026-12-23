#include <nitro/types.h>

#pragma thumb on
BOOL STDi_IsSpace(s32 c)
{
    BOOL r = FALSE;
    u32 d = c - 9;
    if (d <= 0x17 && (0x80001f & (1 << d))) {
        r = TRUE;
    }
    return r;
}
#pragma thumb reset
