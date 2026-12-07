/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203c0[];
s32 func_020d647c();
s32 func_020d6360();

void func_0208dc58(void) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(u32 *)((u8 *)data_021203c0 + 0x4);
    func_020d647c(t1, 0x4000208);
    u32 t2 = *(u32 *)data_021203c0;
    func_020d6360(1, t2);
}

#pragma thumb reset
