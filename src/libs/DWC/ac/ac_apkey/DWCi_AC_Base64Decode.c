#include <nitro/types.h>

#pragma thumb on

u32 DWCi_AC_Base64CharToValue(u8 c);

s32 DWCi_AC_Base64Decode(const u8 *src, u8 *dst, u32 len, u32 cap) {
    u32 buf;
    u32 w;
    s32 rem;
    s32 full;
    u32 out;
    s32 i;
    u32 v;
    s32 j;

    out = (len * 3) >> 2;
    if (cap >= out) {
        rem = len & 3;
        full = len - rem;
    } else {
        return -1;
    }
    for (i = 0; i < full; i += 4) {
        v = 0;
        for (j = 0; j < 4; j++) {
            v |= DWCi_AC_Base64CharToValue(src[i + j]) << ((3 - j) * 6);
        }
        buf = v;
        for (j = 0; j < 3; j++) {
            dst[i / 4 * 3 + j] = ((u8 *)&buf)[2 - j];
        }
    }
    if (rem != 0) {
        v = 0;
        w = 0;
        for (j = 0; j < rem; j++) {
            v |= DWCi_AC_Base64CharToValue(src[full + j]) << ((3 - j) * 6);
            w |= v;
        }
        for (j = 0; j < rem; j++) {
            dst[full * 3 / 4 + j] = ((u8 *)&w)[2 - j];
        }
    }
    return out;
}

#pragma thumb reset
