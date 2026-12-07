/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad70c();
s32 func_020acda8();
s32 func_020aeda4();

void func_020af16c(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x18) == 0) {
        *(u32 *)((u8 *)p0 + 0x18) = 1;
        func_020ad70c(p0, 1);
        s32 t0 = func_020acda8(p0);
        if (t0 != 0) {
            func_020aeda4(p0);
        }
    }
}

#pragma thumb reset
