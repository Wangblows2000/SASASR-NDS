/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae30();

void func_020a85c4(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)p0 + 0x3b4);
    s32 t1 = *(u32 *)p0;
    if (t0 != 0) {
        func_0209ae30(t0);
        *(u32 *)((u8 *)t1 + 0x3b4) = 0;
    }
}

#pragma thumb reset
