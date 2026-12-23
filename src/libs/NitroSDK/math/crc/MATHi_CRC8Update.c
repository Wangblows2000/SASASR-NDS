#include <nitro/types.h>

#pragma thumb on

void MATHi_CRC8Update(const u8 *table, u8 *crcp, const u8 *data, u32 len) {
    u32 i;
    u8 crc = *crcp;
    for (i = 0; i < len; i++) {
        crc = table[(u8)(crc ^ *data++)];
    }
    *crcp = crc;
}

#pragma thumb reset
