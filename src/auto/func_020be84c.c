/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bb4e0();
s32 func_020bf6c8();
s32 func_020bf01c();
s32 func_020be7b8();

s32 func_020be84c(u8 *p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 4) {
        s32 t2 = func_020bb4e0(p0, t0);
        if (t2 != 0) {
            return 1;
        }
    }
    *(u8 *)((u8 *)t1 + 0x455) = 0;
    *(u32 *)((u8 *)t1 + 0x1d4) = 0;
    *(u8 *)((u8 *)t1 + 0x454) = 0;
    func_020bf6c8((t1 + 0x2ec), 0x1d4, 0);
    func_020bf01c((t1 + 0x3a4));
    s32 t3 = func_020be7b8(p0);
    return t3;
}

#pragma thumb reset
