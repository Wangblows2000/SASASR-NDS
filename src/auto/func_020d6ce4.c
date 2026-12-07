/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d8054();

void func_020d6ce4(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xb0);
    if (t0 != 0) {
        func_020d8054(t0);
    }
}

#pragma thumb reset
