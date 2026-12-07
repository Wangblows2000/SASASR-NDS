/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020be930();
s32 func_020bb70c();

void func_020bb7d8(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            func_020be930(p0, t0, t1);
            return;
        }
        func_020bb70c();
    }
}

#pragma thumb reset
