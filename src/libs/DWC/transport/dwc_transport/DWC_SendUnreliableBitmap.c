#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_GetGT2ConnectionByAid(u8 aid);
u8 DWC_GetMyAID(void);
BOOL DWC_SendUnreliable(u8 aid, const void *buf, s32 size);
BOOL DWCi_SendUnreliableByHost(u32 mask, const void *buf, s32 size);

u32 DWC_SendUnreliableBitmap(u32 mask, const void *buf, s32 size) {
    u8 i;
    u32 conn;
    u32 bit;
    u32 single;
    u32 multi;

    conn = 0;
    for (i = 0; i < 32; i++) {
        if (DWCi_GetGT2ConnectionByAid(i)) {
            conn |= 1 << i;
        }
    }
    single = mask & conn & ~(1 << DWC_GetMyAID());
    multi = mask & ~conn & ~(1 << DWC_GetMyAID());
    for (i = 0; i < 32; i++) {
        bit = (i != 0) ? (1 << i) : 1;
        if (single & bit) {
            if (!DWC_SendUnreliable(i, buf, size)) {
                mask &= ~bit;
            }
        }
    }
    if (multi) {
        if (!DWCi_SendUnreliableByHost(multi, buf, size)) {
            mask &= ~multi;
        }
    }
    return mask;
}

#pragma thumb reset
