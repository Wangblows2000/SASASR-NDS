/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a7c[];
extern u8 data_021294e4[];
s32 func_020dac48();

void func_020ce360(void) {
    s32 t0 = *(volatile u32 *)0x4000000;
    *(u16 *)data_02113a7c = 0;
    *(u16 *)data_021294e4 = ((u32)(0x30000 & t0) >> 0x10);
    *(volatile u32 *)0x4000000 = (t0 & 0xfffcffff);
    func_020dac48((t0 & 0xfffcffff), 0x4000000, 0xfffcffff);
}

#pragma thumb reset
