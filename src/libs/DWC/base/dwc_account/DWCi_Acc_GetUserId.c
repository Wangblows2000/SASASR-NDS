#include <nitro/types.h>

#pragma thumb on
u64 DWCi_Acc_GetUserId(const u32 *p) {
    return ((u64)(p[0] & 0x7ff) << 32) | p[1];
}
#pragma thumb reset
