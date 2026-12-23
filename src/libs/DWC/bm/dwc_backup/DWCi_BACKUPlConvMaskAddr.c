#include <nitro/types.h>

#pragma thumb on

void DWCi_BACKUPlConvMaskAddr(s32 bits, u8 *out) {
    s32 i;
    u32 mask = (0xffffffff >> bits) ^ 0xffffffff;
    for (i = 0; i < 4; i++) {
        out[i] = mask >> (24 - i * 8);
    }
}

#pragma thumb reset
