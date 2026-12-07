// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
BOOL func_02064b60(void *a, u32 b);
void func_02064c18(void *a, u32 b, u32 c);
void func_02064ac0(void *a, u32 b, u32 c, u32 d, u32 e, u32 f);

BOOL func_02007294(void *self, u32 a, u32 b) {
    if (func_02064b60(data_02118c0c, 0x635df977)) {
        func_02064c18(data_02118c0c, 0x1ae50aec, a);
        func_02064c18(data_02118c0c, 0xeaf3bad1, b);
        func_02064ac0(data_02118c0c, 0x635df977, 0x87ea5032, 0xd5af5591, 0, 1);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
