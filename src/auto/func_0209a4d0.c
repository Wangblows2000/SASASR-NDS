/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];

s32 func_0209a4d0(void) {
    s32 t0 = *(u32 *)data_02120d5c;
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x724);
    }
    return 0;
}

#pragma thumb reset
