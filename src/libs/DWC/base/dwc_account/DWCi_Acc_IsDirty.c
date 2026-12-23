#include <nitro/types.h>

#pragma thumb on
BOOL DWCi_Acc_IsDirty(const u8 *o) {
    return (*(u32 *)(o + 0x20) & 1) == 1;
}
#pragma thumb reset
