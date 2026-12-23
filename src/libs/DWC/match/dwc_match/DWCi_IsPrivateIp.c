#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_IsPrivateIp(u32 ip) {
    u32 h = ((ip >> 24) & 0xff) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    u8 a = (u8)((h & 0xff000000) >> 24);
    u8 b = (u8)((h & 0xff0000) >> 16);
    if (a == 10) {
        return TRUE;
    }
    if (a == 0xac && b >= 0x10 && b <= 0x1f) {
        return TRUE;
    }
    if (a == 0xc0 && b == 0xa8) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
