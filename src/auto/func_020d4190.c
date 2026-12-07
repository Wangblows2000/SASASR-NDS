/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021295f0[];
s32 func_020d404c();

void func_020d4190(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_021295f0 + 0x10);
    *(u32 *)((u8 *)t0 + 0x1320) = 1;
    func_020d404c(p0, 0x1320, t0);
}

#pragma thumb reset
