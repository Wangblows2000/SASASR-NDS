#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

#pragma thumb on

void RakuRaku_Free(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0xc))(p0, *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0xc));
}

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

