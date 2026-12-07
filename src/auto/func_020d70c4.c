/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113c94[];
s32 func_020d70ec();

void func_020d70c4(void) {
    if (*(u32 *)((u8 *)data_02113c94 + 0x4) == -1) {
        *(u32 *)((u8 *)data_02113c94 + 0x4) = 0x80000001;
        s32 t0 = func_020d70ec(0x80000001, -1);
        *(u32 *)((u8 *)data_02113c94 + 0x4) = (t0 | *(u32 *)((u8 *)data_02113c94 + 0x4));
    }
}

#pragma thumb reset
