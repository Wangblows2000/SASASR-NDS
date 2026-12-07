/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0206c68c();

void func_0204da74(s32 p0, s32 p1) {
    func_0206c68c(((u8 *)p1 + 0x14), *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xc00));
}

#pragma thumb reset
