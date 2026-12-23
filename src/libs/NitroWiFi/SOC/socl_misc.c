#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_misc.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_close.h"

#pragma thumb on

s32 SOCLi_RoundUp4(s32 p0) {
    return ((s32)((u8 *)p0 + 0x3) & ~3);
}

void SOCLi_InitSocketCount(void) {
    MI_CpuFill8(((u8 *)&SOCLiSocketCount), 0, 8);
}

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

static inline BOOL IsHostPart(u32 mask, u32 addr) {
    BOOL r = FALSE;
    u32 host = addr & ~mask;
    if ((host ^ ~mask) != 0 && host != 0) {
        r = TRUE;
    }
    return r;
}

static inline BOOL IsNotLoopback_SOCLi_IsHostAddress(u32 mask, u32 addr) {
    BOOL r = FALSE;
    if (IsHostPart(mask, addr) && ((addr & 0xff000000) ^ 0x7f000000) != 0) {
        r = TRUE;
    }
    return r;
}

BOOL SOCLi_IsHostAddress(u32 mask, u32 addr) {
    BOOL r = FALSE;
    if (IsNotLoopback_SOCLi_IsHostAddress(mask, addr) && ((addr & 0xf0000000) ^ 0xe0000000) != 0) {
        r = TRUE;
    }
    return r;
}

BOOL SOCLi_CheckAddressConfig(void) {
    u32 mask = CPSNetMask;

    if (mask == 0 || ((~mask + 1) & ~mask) != 0) {
        return FALSE;
    }
    if (!SOCLi_IsHostAddress(mask, CPSMyIp)) {
        return FALSE;
    }
    if (CPSGatewayIp != 0) {
        if (!SOCLi_IsHostAddress(CPSNetMask, CPSGatewayIp) ||
            (CPSNetMask != 0xffffffff && (CPSMyIp & CPSNetMask) != (CPSGatewayIp & CPSNetMask)) ||
            CPSMyIp == CPSGatewayIp) {
            CPSGatewayIp = 0;
        }
    }
    if (!SOCLi_IsPeerAddress(CPSNetMask, CPSDnsIp[0], CPSMyIp)) {
        CPSDnsIp[0] = 0;
    }
    if (!SOCLi_IsPeerAddress(CPSNetMask, CPSDnsIp[1], CPSMyIp)) {
        CPSDnsIp[1] = 0;
    }
    return TRUE;
}

#pragma thumb reset

