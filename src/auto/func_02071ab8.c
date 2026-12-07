/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bfa4[];
extern u8 data_0211c008[];
s32 func_020d5174();

void func_02071ab8(void) {
    *(u32 *)data_0211bfa4 = 0;
    *(u32 *)((u8 *)data_0211bfa4 + 0x8) = 0;
    *(u32 *)((u8 *)data_0211bfa4 + 0x4) = 0;
    func_020d5174(data_0211c008, 0, 0x1c50);
}

#pragma thumb reset
