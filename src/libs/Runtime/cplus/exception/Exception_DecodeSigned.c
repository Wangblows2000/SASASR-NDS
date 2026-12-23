#include <nitro/types.h>

#pragma thumb on
const u8 *Exception_DecodeSigned(const u8 *p, s32 *out) {
    s32 b0 = ((const s8 *)p)[0];
    u32 b1, b2;
    if (!(b0 & 1)) {
        *out = b0 >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(b0 & 2)) {
        *out = ((b0 >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(b0 & 4)) {
        *out = ((b0 >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    *out = ((b0 >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}
#pragma thumb reset
