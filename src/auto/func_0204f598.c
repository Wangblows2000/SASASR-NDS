/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114f18[];
s32 func_02037174();
extern u8 data_027e018c[];
s32 func_02043180();
s32 func_020d83e8();
s32 func_02037110();
extern u8 data_02114998[];
extern u8 data_021149ac[];
s32 func_02016cdc();

void func_0204f598(void) {
    u32 t0 = *(u32 *)data_02114f18;
    func_02037174(t0);
    u16 t1 = *(volatile u16 *)0x4000304;
    u32 t2 = *(u32 *)data_027e018c;
    func_02043180(t2);
    u16 t3 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    func_020d83e8(1);
    u32 t4 = *(u32 *)data_02114f18;
    func_02037110(t4);
    *(u32 *)data_02114998 = 2;
    *(u32 *)data_021149ac = 0;
    func_02016cdc(2, data_021149ac, 0);
}

#pragma thumb reset
