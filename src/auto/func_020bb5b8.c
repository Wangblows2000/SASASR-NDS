/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020beb74();
s32 func_020bb574();

void func_020bb5b8(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0x9) != 0) {
            func_020beb74(t0);
        }
        func_020bb574(t0);
    }
}

#pragma thumb reset
