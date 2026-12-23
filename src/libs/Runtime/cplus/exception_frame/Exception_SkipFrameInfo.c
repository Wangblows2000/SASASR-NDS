#include <nitro/types.h>

const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);

#pragma thumb on

const u8 *Exception_SkipFrameInfo(const u8 *p) {
    u32 val;
    u8 flags = p[0];
    p = Exception_DecodeUnsigned(p + 2, &val);
    if (flags & 0x40) {
        p = Exception_DecodeUnsigned(p, &val);
    }
    return p;
}

#pragma thumb reset
