/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0206c68c();

void func_0204da40(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = (*(u32 *)data_027e0064 + 0xacc);
    s32 v2 = t1;
    if ((u32)t0 >= (u32)5) {
        v2 = 0;
    } else {
        v2 = *(u32 *)((u8 *)(v2 + (t0 << 2)) + 0x120);
    }
    func_0206c68c(((u8 *)p1 + 0x14), v2, v2);
}

#pragma thumb reset
