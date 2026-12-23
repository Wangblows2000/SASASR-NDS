#include <nitro/types.h>

extern u32 CPSNetMask;
extern u32 CPSMyIp;
extern u32 CPSGatewayIp;
extern u32 CPSDnsIp[2];
BOOL SOCLi_IsHostAddress(u32 mask, u32 addr);
BOOL SOCLi_IsPeerAddress(u32 mask, u32 addr, u32 self);

#pragma thumb on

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
