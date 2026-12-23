#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 WCM_GetAllowedChannel(void);

static inline BOOL bitSet(u16 bit) {
    if (WCM_GetAllowedChannel() & bit) {
        return TRUE;
    } else {
        return FALSE;
    }
}

s8 DWCi_AC_GetHiddenChannel(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 mask = *(u16 *)(o + 0xd16);
    u8 i;
    u8 cnt;
    if (mask == 0) {
        return -1;
    }
    i = 0;
    cnt = 0;
    for (; i < *(u16 *)(o + 0xd1e); i++) {
        s32 bit = 1 << i;
        if (mask & bit) {
            if (cnt == o[0xd15]) {
                if (bitSet(bit) == TRUE) {
                    return i;
                }
                o[0xd15]++;
            }
            cnt++;
        }
    }
    return -1;
}

#pragma thumb reset
