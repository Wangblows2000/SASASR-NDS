/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120450[];

s32 func_02090e28(void) {
    s32 t0 = *(u32 *)data_02120450;
    if (t0 != 0) {
        if (*(u32 *)((u8 *)t0 + 0x4) == 5) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
