/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf70[];
s32 func_0206f5d4();

s32 func_0206f4e4(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf70 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    if (*(u32 *)t0 != 0) {
        *(u16 *)((u8 *)t0 + 0x4) = 3;
        func_0206f5d4(3, t0);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)data_0211bf70 + 0x4) + 0x11) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
