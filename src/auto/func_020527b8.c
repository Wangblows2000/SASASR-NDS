/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015dd8();

void func_020527b8(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    s32 t1 = *(u32 *)data_027e0064;
    s32 t2 = *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x11c);
    if (v0 != t2) {
        *(u8 *)((u8 *)t1 + 0x11c) = v0;
        func_02015dd8(*(u32 *)data_027e0064, data_027e0064, t2, t1);
    }
}

#pragma thumb reset
