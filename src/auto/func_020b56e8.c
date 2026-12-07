/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020b5490();
s32 func_020d8410();
s32 func_020d5174();

void func_020b56e8(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020b5490();
    if (t1 == 0) {
        func_020d8410(t0);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)t1 + 0x12c4);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t1 + 0x12c8);
        if (t3 > 0) {
            func_020d5174(t2, 0, t3, t2);
        }
    }
    func_020d8410(t0);
}

#pragma thumb reset
