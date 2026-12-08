// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void func_020779c4(s32 unused, u32 *table);

u32 func_0207798c(u32 crc, const u8 *p, s32 len, s32 ready, u32 *table) {
    s32 i;
    if (ready == 0) {
        func_020779c4(ready, table);
    }
    for (i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(u8)(p[i] ^ crc)];
    }
    return crc;
}

#pragma thumb reset
