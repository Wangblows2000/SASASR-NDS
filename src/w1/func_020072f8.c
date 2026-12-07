// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
BOOL func_02064b60(void *a, u32 b);
void func_02064ac0(void *a, u32 b, u32 c, u32 d, u32 e, u32 f);

BOOL func_020072f8(void *self) {
    if (func_02064b60(data_02118c0c, 0x635df977)) {
        func_02064ac0(data_02118c0c, 0x635df977, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
