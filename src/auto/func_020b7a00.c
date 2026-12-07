/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020bb7d8();
s32 func_020d8410();

s32 func_020b7a00(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0xa0);
    s32 t1 = func_020d83fc();
    u32 t2 = *(u32 *)(t0 + 0xf8);
    if (t2 != 0) {
        *(u32 *)(t0 + 0xf8) = 0;
        func_020bb7d8(t2);
    }
    func_020d8410(t1);
    return t2;
}

#pragma thumb reset
