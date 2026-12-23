#include <nitro/types.h>

#pragma thumb on
BOOL Racer_IsAllStarActive(u8 *p)
{
    return *(s32 *)(p + 0x958) > 0;
}
#pragma thumb reset
