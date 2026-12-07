/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0206c650();

void func_02053250(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1485) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
