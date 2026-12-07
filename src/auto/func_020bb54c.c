/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020be84c();
s32 func_020bb4e0();

s32 func_020bb54c(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            s32 t2 = func_020be84c(t0, t1);
            return t2;
        }
        s32 t3 = func_020bb4e0();
        return t3;
    }
    return 1;
}

#pragma thumb reset
