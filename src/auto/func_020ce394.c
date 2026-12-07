/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a7c[];
extern u8 data_021294e4[];

s32 func_020ce394(void) {
    *(u16 *)data_02113a7c = 1;
    u16 t0 = *(u16 *)data_021294e4;
    if (t0 != 0) {
        u32 t1 = *(volatile u32 *)0x4000000;
        *(volatile u32 *)0x4000000 = ((t0 << 0x10) | (t1 & 0xfffcffff));
        return ((t0 << 0x10) | (t1 & 0xfffcffff));
    }
    u32 t2 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (((u32)0x4000000 >> 0xa) | t2);
    return (((u32)0x4000000 >> 0xa) | t2);
}

#pragma thumb reset
