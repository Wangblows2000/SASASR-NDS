#include <nitro/types.h>
#include "libs/NitroSDK/math/crc.h"

#pragma thumb on

void MATHi_CRC8InitTable(u8 *table, u32 poly) {
    u32 r;
    u32 i;
    u32 j;
    for (i = 0; i < 256; i++) {
        r = i;
        for (j = 0; j < 8; j++) {
            if (r & 0x80) {
                r = (r << 1) ^ poly;
            } else {
                r <<= 1;
            }
        }
        table[i] = r;
    }
}

void MATHi_CRC8Update(const u8 *table, u8 *crcp, const u8 *data, u32 len) {
    u32 i;
    u8 crc = *crcp;
    for (i = 0; i < len; i++) {
        crc = table[(u8)(crc ^ *data++)];
    }
    *crcp = crc;
}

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

void MATHi_CRC16UpdateRev(const u16 *table, u16 *crcp, const u8 *data, u32 len) {
    u32 i;
    u32 crc = *crcp;
    for (i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(u8)(crc ^ *data++)];
    }
    *crcp = crc;
}

void MATHi_CRC32InitTableRev(u32 *table, u32 poly) {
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

void MATHi_CRC32UpdateRev(const u32 *table, u32 *crcp, const u8 *data, u32 len) {
    u32 i;
    u32 crc = *crcp;
    for (i = 0; i < len; i++, data++) {
        crc = (crc >> 8) ^ table[(u8)(crc ^ *data)];
    }
    *crcp = crc;
}

u8 MATH_CalcCRC8(void *a, void *b, void *c) {
    u8 r = 0;
    MATHi_CRC8Update(a, &r, b, (u32)c);
    return r;
}

u16 MATH_CalcCRC16(void *a, void *b, void *c) {
    u16 r = 0;
    MATHi_CRC16UpdateRev(a, &r, b, (u32)c);
    return r;
}

u32 MATH_CalcCRC32(void *a, void *b, void *c) {
    u32 r = ~0;
    MATHi_CRC32UpdateRev(a, &r, b, (u32)c);
    return ~r;
}
#pragma thumb reset

