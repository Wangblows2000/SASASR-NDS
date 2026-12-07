/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02004c00();

void func_02049a60(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xa8);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        if (t1 != 0) {
            func_02004c00(t1, 8);
        }
    }
}

#pragma thumb reset
