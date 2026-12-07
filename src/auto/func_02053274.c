/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0201524c();
s32 func_0206c650();

void func_02053274(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 < 0x18) {
        func_0201524c((*(u32 *)data_027e0064 + 0x58), ((u32)(t0 << 0x18) >> 0x18));
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
