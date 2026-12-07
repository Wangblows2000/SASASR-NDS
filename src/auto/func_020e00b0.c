/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d66f4();
s32 func_020d8410();

void func_020e00b0(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    if (t0 == 0) {
        func_020d66f4(p0, t0);
    }
    func_020d8410(*(u32 *)((u8 *)p1 + 0x4));
}

#pragma thumb reset
