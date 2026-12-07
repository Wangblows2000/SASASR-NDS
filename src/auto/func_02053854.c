/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_020157c8();
s32 func_0206c68c();

void func_02053854(s32 p0, s32 p1) {
    s32 t0 = func_020157c8((*(u32 *)data_027e0064 + 0x26c), *(u32 *)data_027e0064);
    func_0206c68c(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
