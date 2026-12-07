/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129668[];
s32 func_020d5174();

void func_020d4874(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02129668 + 0x4);
    if (t0 != 0) {
        func_020d5174((t0 + ((s32)((u8 *)p0 + -0x1) << 5)), 0, 0x1e);
        *(u32 *)((u8 *)(*(u32 *)((u8 *)data_02129668 + 0x4) + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x1e0) = 0;
    }
}

#pragma thumb reset
