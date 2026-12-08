#include <nitro/types.h>

#pragma thumb on

BOOL func_0209c044(const u32 *addr) {
    u32 x = *addr;
    u32 a = (u8)(x >> 24) | ((x >> 8) & 0x0000ff00) | ((x << 8) & 0x00ff0000) | ((x << 24) & 0xff000000);
    s32 b0 = (u8)(a >> 24);
    s32 b1 = (u8)(a >> 16);
    if (b0 == 10) {
        return TRUE;
    }
    if (b0 == 0xac && b1 >= 16 && b1 <= 31) {
        return TRUE;
    }
    if (b0 == 0xc0 && b1 == 0xa8) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
