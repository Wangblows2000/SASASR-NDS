/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0206c650();

void func_020532a0(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 < 0x18) {
        s32 t1 = *(u32 *)data_027e0064;
        if (*(u8 *)((*(u32 *)data_027e0064 + (t0 << 2)) + 0x5a) != 0) {
            func_0206c650(((u8 *)p1 + 0x14), 1, t1, t0);
            return;
        }
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
