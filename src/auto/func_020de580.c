/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de234();
extern u8 data_0212b748[];

s32 func_020de580(void) {
    s32 t0 = func_020de234();
    if (t0 != 0) {
        return 0;
    }
    return *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212b748 + 0x4) + 0x4);
}

#pragma thumb reset
