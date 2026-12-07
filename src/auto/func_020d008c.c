/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cfef0();
extern u8 data_0212953c[];

void func_020d008c(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0x7fffffff & t0);
    func_020cfef0(data_0212953c, t0, 0x4001000);
}

#pragma thumb reset
