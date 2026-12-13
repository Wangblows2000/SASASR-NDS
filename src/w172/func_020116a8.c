#include <nitro/types.h>

#pragma thumb on
BOOL func_020116a8(u8 *p)
{
    return *(s32 *)(p + 0x954) > 0;
}
#pragma thumb reset
