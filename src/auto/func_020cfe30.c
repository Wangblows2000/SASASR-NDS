/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cfdf0();
extern u8 data_02129532[];

void func_020cfe30(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0xbfffffff & t0);
    func_020cfdf0(data_02129532, t0, 0x4000000);
}

#pragma thumb reset
