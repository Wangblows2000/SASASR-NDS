#include <nitro/types.h>

#pragma thumb on
BOOL Racer_IsViewFlipped(u8 *p)
{
    return *(s32 *)(p + 0x954) > 0;
}
#pragma thumb reset
