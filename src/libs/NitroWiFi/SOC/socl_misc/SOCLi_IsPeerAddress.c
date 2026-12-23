#include <nitro/types.h>

#pragma thumb on

static inline BOOL IsNotBroadcast(s32 mask, s32 addr, s32 self) {
    BOOL r = TRUE;
    if (((self ^ addr) & mask) == 0 && ((addr & ~mask) ^ ~mask) == 0) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsUnicastPeer(u32 mask, u32 addr, u32 self) {
    BOOL r = FALSE;
    if (addr != 0xffffffff && addr != 0 && self != addr &&
        (((self ^ addr) & mask) != 0 || (~mask & addr) != 0) &&
        IsNotBroadcast(mask, addr, self)) {
        r = TRUE;
    }
    return r;
}

static inline BOOL IsNotLoopback(u32 mask, u32 addr, u32 self) {
    BOOL r = FALSE;
    if (IsUnicastPeer(mask, addr, self) && ((addr & 0xff000000) ^ 0x7f000000) != 0) {
        r = TRUE;
    }
    return r;
}

BOOL SOCLi_IsPeerAddress(u32 mask, u32 addr, u32 self) {
    BOOL r = FALSE;
    if (IsNotLoopback(mask, addr, self) && ((addr & 0xf0000000) ^ 0xe0000000) != 0) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
