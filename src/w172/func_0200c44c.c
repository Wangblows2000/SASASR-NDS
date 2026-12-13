#include <nitro/types.h>

#pragma thumb on
void func_0200c44c(u8 *p, s32 v)
{
    if (*(s32 *)(p + 0x290) < v)
        *(s32 *)(p + 0x290) = v;
}
#pragma thumb reset
