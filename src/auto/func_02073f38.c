/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020743bc();
extern u8 data_0211dd00[];

s32 func_02073f38(u8 *p0) {
    s32 t0 = func_020743bc(0x20, 0x20, p0);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)data_0211dd00 + 0x8) = ((*(u16 *)p0 << 3) - 0x400);
    return 1;
}

#pragma thumb reset
