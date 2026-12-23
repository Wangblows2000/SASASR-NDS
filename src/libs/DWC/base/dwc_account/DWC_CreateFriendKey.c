#include <nitro/types.h>

u64 DWC_Acc_CreateFriendKey(void *o, u32 a, u32 b);

#pragma thumb on
u64 DWC_CreateFriendKey(u8 *o) {
    u64 r = 0;
    if (*(u32 *)(o + 0x1c) != 0) {
        r = DWC_Acc_CreateFriendKey(*(void **)(o + 0x1c), *(u32 *)(o + 0x24), 1);
    }
    return r;
}
#pragma thumb reset
