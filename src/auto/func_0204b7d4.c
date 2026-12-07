/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021184c8[];
extern u8 data_02118c80[];
s32 func_020655c8();

void func_0204b7d4(void) {
    if (*(u32 *)((u8 *)data_021184c8 + 0x4) == 1) {
        s32 t0 = func_020655c8(data_02118c80, *(u32 *)((u8 *)data_021184c8 + 0xc));
        if (t0 != 0) {
            *(u32 *)((u8 *)data_021184c8 + 0x4) = 2;
        }
    }
}

#pragma thumb reset
