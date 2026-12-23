#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 f4[0xc];
    u8 f10[0xc];
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x14];
    u32 f3c;
} UnkStruct_02075084;

void MI_CpuFill8(void *p, u32 v, u32 n);
void DWCi_Acc_CreateTempLoginId(void *p);
void DWCi_Acc_SetFlag_DataType(void *p, u32 v);
void MATHi_CRC32InitTableRev(void *table, u32 poly);
u32 MATH_CalcCRC32(void *table, const void *data, u32 len);

void DWCi_Acc_CreateUserData(UnkStruct_02075084 *c, u32 x) {
    u8 table[0x400];
    MI_CpuFill8(c, 0, sizeof(*c));
    c->f0 = sizeof(*c);
    c->f1c = 0;
    c->f24 = x;
    DWCi_Acc_CreateTempLoginId(c->f4);
    DWCi_Acc_SetFlag_DataType(c->f10, 0);
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    c->f3c = MATH_CalcCRC32(table, c, 0x3c);
    c->f20 |= 1;
}

#pragma thumb reset
