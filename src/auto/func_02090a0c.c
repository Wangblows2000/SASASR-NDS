/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120450[];
s32 func_02071c1c();

void func_02090a0c(void) {
    s32 t0 = *(u32 *)data_02120450;
    if (t0 != 0) {
        func_02071c1c(t0);
        *(u32 *)((u8 *)*(u32 *)data_02120450 + 0x4) = 0;
        *(u32 *)((u8 *)*(u32 *)data_02120450 + 0x30) = 0;
    }
}

#pragma thumb reset
