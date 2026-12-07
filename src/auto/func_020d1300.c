/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129600[];
s32 func_020d1f88();

s32 func_020d1300(s32 p0) {
    s32 t0 = *(u32 *)data_02129600;
    if (t0 != 0) {
        s32 t1 = func_020d1f88(p0, t0);
        if (t1 != 0) {
            if (*(u32 *)((u8 *)(*(u32 *)data_02129600 + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x14e8) == 7) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma thumb reset
