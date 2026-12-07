/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c1c0();
s32 func_0206c198();

void func_0206c61c(u8 *p0, u8 *p1) {
    if ((s32)p0 != (s32)p1) {
        func_0206c1c0();
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
        *(u32 *)p0 = *(u32 *)p1;
        func_0206c198(p0);
    }
}

#pragma thumb reset
