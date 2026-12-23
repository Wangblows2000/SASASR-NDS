#include <nitro/types.h>

#pragma thumb on

void MATHi_CRC16UpdateRev(const u16 *table, u16 *crcp, const u8 *data, u32 len) {
    u32 i;
    u32 crc = *crcp;
    for (i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(u8)(crc ^ *data++)];
    }
    *crcp = crc;
}

#pragma thumb reset
