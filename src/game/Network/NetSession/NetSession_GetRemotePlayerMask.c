#include <nitro/types.h>

#pragma thumb on
u32 NetSession_GetRemotePlayerMask(u8 *p)
{
    return *(u32 *)(p + 0xd0) & ~(1 << p[0xd5]);
}
#pragma thumb reset
