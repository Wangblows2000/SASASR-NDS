#include <nitro/types.h>

#pragma thumb on
s32 RakuRaku_ByteToHex(char *buf, s32 v) {
    u8 b = v;
    s32 lo;
    char *p;
    s32 i;
    s32 hi;
    p = buf;
    hi = (b & 0xf0) >> 4;
    i = 0;
    lo = b & 0xf;
    for (; i < 2; i++) {
        if (hi <= 9) {
            hi += '0';
        } else {
            hi += 'A' - 10;
        }
        *p++ = hi;
        hi = lo;
    }
    *p = 0;
    return p - buf;
}
#pragma thumb reset
