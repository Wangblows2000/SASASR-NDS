#include <nitro/types.h>

#pragma thumb on

u32 DWCi_AC_PrefixToNetmask(u8 n) {
    s32 i;
    s32 cnt;
    u32 v;
    cnt = 0x20 - n;
    v = 0xffffffff;
    for (i = 0; i < cnt; i++) {
        v <<= 1;
    }
    return (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
}

#pragma thumb reset
