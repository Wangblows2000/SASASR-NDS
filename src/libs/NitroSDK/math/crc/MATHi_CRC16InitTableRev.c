#include <nitro/types.h>

#pragma thumb on

void MATHi_CRC16InitTableRev(u16 *table, u32 poly) {
    u32 r;
    u32 i;
    u32 j;
    for (i = 0; i < 256; i++) {
        r = i;
        for (j = 0; j < 8; j++) {
            if (r & 1) {
                r = (r >> 1) ^ poly;
            } else {
                r >>= 1;
            }
        }
        table[i] = r;
    }
}

#pragma thumb reset
