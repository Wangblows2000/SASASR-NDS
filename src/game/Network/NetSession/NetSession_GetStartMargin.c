#include <nitro/types.h>

#pragma thumb on

extern u32 data_027e018c;
s32 NetManager_GetLinkType(u32 a);

s32 NetSession_GetStartMargin(void)
{
    switch (NetManager_GetLinkType(data_027e018c)) {
    case 2:
        return 2;
    case 1:
        return 2;
    case 3:
    default:
        return 100;
    }
}

#pragma thumb reset
