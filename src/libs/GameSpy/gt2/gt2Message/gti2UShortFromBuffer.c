#include <nitro/types.h>

#pragma thumb on

u32 gti2UShortFromBuffer(const u8 *data, s32 i) {
    return (u16)((data[i] << 8) & 0xff00) | data[(u32)(i + 1)];
}

#pragma thumb reset
