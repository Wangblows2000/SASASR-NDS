#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 w[3];
} UnkStruct_02075298_id;

typedef struct {
    u32 f0;
    u8 f4[0xc];
    UnkStruct_02075298_id f10;
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x14];
    u32 f3c;
} UnkStruct_02075298;

void MATHi_CRC32InitTableRev(void *table, u32 poly);
u32 MATH_CalcCRC32(void *table, const void *data, u32 len);

void DWCi_Acc_SetLoginIdToUserData(UnkStruct_02075298 *c, const UnkStruct_02075298_id *id, u32 x) {
    u8 table[0x400];
    c->f10 = *id;
    c->f1c = x;
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    c->f3c = MATH_CalcCRC32(table, c, 0x3c);
    c->f20 |= 1;
}

#pragma thumb reset
