/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d649c();
extern u8 data_02114fcc[];
void func_020390d4();
s32 func_020d6360();

s32 func_02039084(void) {
    func_020d649c();
    *(volatile u16 *)0x4000208 = 1;
    *(volatile u32 *)0x4000000 = ((*(volatile u32 *)0x4000000 & -7937) | 0x1100);
    s32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = ((-7937 & *(volatile u32 *)0x4001000) | 0x1100);
    *(u8 *)data_02114fcc = 1;
    s32 t1 = func_020d6360(1, (u32)func_020390d4, t0, 0x4001000);
    return t1;
}

#pragma thumb reset
