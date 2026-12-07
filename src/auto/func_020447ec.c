/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117838[];
s32 func_02044088();

void func_020447ec(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02117838 + 0x4);
    if ((s32)p0 != 0) {
        func_02044088(t0, data_02117838);
    }
    *(u8 *)((u8 *)t0 + 0x31ac) = 1;
}

#pragma thumb reset
