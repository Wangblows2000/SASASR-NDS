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

s8 DWCi_AC_GetFirstChannel(BOOL odd) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    s32 i;
    u16 bit;
    if (!odd) {
        i = 0;
        bit = 1;
    } else {
        i = 1;
        bit = 2;
    }
    for (; i <= *(u16 *)(o + 0xd1e); i += 2) {
        if (bitSet(bit) == TRUE) {
            break;
        }
        bit <<= 2;
    }
    if (i > *(u16 *)(o + 0xd1e)) {
        return odd ? 1 : 0;
    }
    return i;
}

#pragma thumb reset
