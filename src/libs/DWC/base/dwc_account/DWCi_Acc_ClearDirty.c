#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x18];
    u32 f3c;
} UnkStruct_020752fc;

void MATHi_CRC32InitTableRev(void *table, u32 poly);
u32 MATH_CalcCRC32(void *table, const void *data, u32 len);

void DWCi_Acc_ClearDirty(UnkStruct_020752fc *c) {
    u8 table[0x400];
    c->f20 &= ~1;
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    c->f3c = MATH_CalcCRC32(table, c, 0x3c);
}

#pragma thumb reset
