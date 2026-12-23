#include <nitro/types.h>

#pragma thumb on
void ResourceManager_ctor(u8 *p)
{
    u32 *q = (u32 *)p;
    do {
        *q = 0xFFFFFFFF;
        q += 4;
    } while (q < (u32 *)(p + 0x400));
    *(u32 *)(p + 0x400) = 0;
}
#pragma thumb reset
