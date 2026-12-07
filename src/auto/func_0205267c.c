/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02013e90();

void func_0205267c(s32 p0, u8 *p1) {
    func_02013e90((*(u32 *)data_027e0064 + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)data_027e0064);
}

#pragma thumb reset
