#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
} UnkStruct_020751f8;

void MATHi_CRC32InitTableRev(void *table, u32 poly);
s32 MATH_CalcCRC32(void *table, const void *data, u32 len);

BOOL DWC_CheckUserData(UnkStruct_020751f8 *c) {
    u8 table[0x400];
    s32 crc;
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    crc = MATH_CalcCRC32(table, c, 0x3c);
    if (crc == c->f3c) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
