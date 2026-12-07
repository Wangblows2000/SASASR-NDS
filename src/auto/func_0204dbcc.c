/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02014ddc();
s32 func_0206c650();

void func_0204dbcc(s32 p0, u8 *p1) {
    s32 t0 = func_02014ddc((*(u32 *)data_027e0064 + 0x174), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
