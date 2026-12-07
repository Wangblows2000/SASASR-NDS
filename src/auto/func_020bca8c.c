/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113774[];
extern u8 data_02129724[];
s32 func_020d6ec4();
s32 func_020d6e5c();

s32 func_020bca8c(void) {
    if ((u32)*(u32 *)((u8 *)data_02113774 + 0x4) < (u32)0x20) {
        s32 t0 = *(u32 *)((u8 *)data_02129724 + 0x4);
        s32 t1 = func_020d6ec4(*(u32 *)((u8 *)data_02129724 + 0x4));
        func_020d6e5c(t0, *(u32 *)((u8 *)data_02113774 + 0x4));
        return t1;
    }
    return -1;
}

#pragma thumb reset
