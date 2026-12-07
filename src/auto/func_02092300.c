/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021205fc[];
s32 func_020af9b4();

void func_02092300(void) {
    s32 t0 = *(u32 *)data_021205fc;
    if (t0 == 0) {
        func_020af9b4(data_021205fc, t0);
        return;
    }
    *(u32 *)((u8 *)data_021205fc + 0x8) = 1;
}

#pragma thumb reset
