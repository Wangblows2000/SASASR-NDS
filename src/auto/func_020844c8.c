/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208897c();
extern u8 data_0212030c[];
s32 func_020889a0();
s32 func_020848a0();

void func_020844c8(s32 p0) {
    s32 t0 = func_0208897c();
    if (*(u8 *)(t0 + 0xf6) != (s32)p0) {
        *(u8 *)(*(u32 *)((u8 *)data_0212030c + 0x8) + 0x43) = p0;
        func_020889a0(p0);
        func_020848a0();
    }
}

#pragma thumb reset
