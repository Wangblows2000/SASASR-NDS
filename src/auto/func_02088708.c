/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120360[];
void func_020887cc();
s32 func_020ded24();

s32 func_02088708(void) {
    s32 t0 = func_020ded24((u32)func_020887cc, (*(u32 *)data_02120360 + 0x1648));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
