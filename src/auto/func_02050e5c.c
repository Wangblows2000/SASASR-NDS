/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015864();
s32 func_0206c650();

void func_02050e5c(s32 p0, u8 *p1) {
    s32 t0 = func_02015864((*(u32 *)data_027e0064 + 0x26c), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
