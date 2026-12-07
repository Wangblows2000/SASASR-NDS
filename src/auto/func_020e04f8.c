/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e04d4();
extern u8 data_0212c480[];

s32 func_020e04f8(void) {
    func_020e04d4();
    s32 t0 = *(u32 *)((u8 *)data_0212c480 + 0x48);
    if (t0 != 0) {
        ((s32 (*)())t0)(t0);
    }
    return 0;
}

#pragma thumb reset
