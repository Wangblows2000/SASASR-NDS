#include <nitro/types.h>

#pragma thumb on
BOOL func_020115cc(u8 *p)
{
    return *(s32 *)(p + 0x958) > 0;
}
#pragma thumb reset
