/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020b895c();
s32 func_020d8410();

void func_020b8934(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020b895c(p0, p1);
    if (t1 != 0) {
        *(u32 *)t1 = *(u32 *)((u8 *)p1 + 0xb8);
    }
    func_020d8410(t0);
}

#pragma thumb reset
