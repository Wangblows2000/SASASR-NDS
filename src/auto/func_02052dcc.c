/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0201597c();

void func_02052dcc(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if ((u32)t0 < (u32)3) {
        func_0201597c((*(u32 *)data_027e0064 + 0x10), t0);
    }
}

#pragma thumb reset
