/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120450[];

s32 func_020909ac(void) {
    s32 t0 = *(u32 *)data_02120450;
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x1c);
    }
    return 0;
}

#pragma thumb reset
