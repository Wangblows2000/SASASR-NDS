/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c198();

void func_020ade4c(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x90) == 0) {
        *(u32 *)((u8 *)p0 + 0x90) = 1;
        s32 t0 = func_0209c198();
        *(u32 *)((u8 *)p0 + 0x94) = t0;
    }
}

#pragma thumb reset
