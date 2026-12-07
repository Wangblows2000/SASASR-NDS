/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf70[];

s32 func_0206f7f0(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf70 + 0x4);
    if (t0 != 0) {
        if (*(u16 *)((u8 *)t0 + 0x4) == 6) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
