/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0206c9c0();
s32 func_0206c6e0();

void func_0204d9a4(s32 p0, s32 p1) {
    s32 t0 = func_0206c9c0(*(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb84), *(u32 *)data_027e0064);
    func_0206c6e0(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
