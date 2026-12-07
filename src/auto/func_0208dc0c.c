/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203c0[];
s32 func_020d647c();
s32 func_020d649c();
s32 func_020d63bc();
void func_0208dc7c();
s32 func_020d6360();
s32 func_020d64e4();
s32 func_020d83e8();

void func_0208dc0c(void) {
    *(u32 *)((u8 *)data_021203c0 + 0x4) = *(volatile u32 *)0x4000210;
    func_020d647c(0x40018);
    func_020d649c(1);
    s32 t0 = func_020d63bc(1);
    *(u32 *)data_021203c0 = t0;
    func_020d6360(1, (u32)func_0208dc7c);
    func_020d64e4(1);
    s32 t1 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    func_020d83e8(t1);
}

#pragma thumb reset
