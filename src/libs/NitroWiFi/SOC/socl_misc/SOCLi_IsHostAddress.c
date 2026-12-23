#include <nitro/types.h>

#pragma thumb on

static inline BOOL IsHostPart(u32 mask, u32 addr) {
    BOOL r = FALSE;
    u32 host = addr & ~mask;
    if ((host ^ ~mask) != 0 && host != 0) {
        r = TRUE;
    }
    return r;
}

static inline BOOL IsNotLoopback(u32 mask, u32 addr) {
    BOOL r = FALSE;
    if (IsHostPart(mask, addr) && ((addr & 0xff000000) ^ 0x7f000000) != 0) {
        r = TRUE;
    }
    return r;
}

BOOL SOCLi_IsHostAddress(u32 mask, u32 addr) {
    BOOL r = FALSE;
    if (IsNotLoopback(mask, addr) && ((addr & 0xf0000000) ^ 0xe0000000) != 0) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
