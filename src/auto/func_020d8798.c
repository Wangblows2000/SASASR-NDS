/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d6d60();
s32 func_020d8410();

void func_020d8798(u8 *p0, s32 p1) {
    s32 t0 = func_020d83fc();
    if ((s32)p1 != 0) {
        *(u32 *)p0 = (*(u32 *)p0 | (s32)p1);
        func_020d6d60(((u8 *)p0 + 0x4));
    }
    func_020d8410(t0);
}

#pragma thumb reset
