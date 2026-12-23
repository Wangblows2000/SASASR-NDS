#include <nitro/types.h>

#pragma thumb on

void MATHi_CRC32UpdateRev(const u32 *table, u32 *crcp, const u8 *data, u32 len) {
    u32 i;
    u32 crc = *crcp;
    for (i = 0; i < len; i++, data++) {
        crc = (crc >> 8) ^ table[(u8)(crc ^ *data)];
    }
    *crcp = crc;
}

#pragma thumb reset
