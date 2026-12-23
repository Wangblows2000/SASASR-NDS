#include <nitro/types.h>

#pragma thumb on

u32 DWCi_AC_ReadIpAddr(const u8 *p) {
    u32 v = 0;
    v |= p[0] << 24;
    v |= p[1] << 16;
    v |= p[2] << 8;
    v |= p[3];
    return (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
}

#pragma thumb reset
