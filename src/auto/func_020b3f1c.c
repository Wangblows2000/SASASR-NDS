/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b3ed0();
s32 func_020b3798();
s32 func_020b2828();
s32 func_0209ae30();

void func_020b3f1c(u8 *p0) {
    func_020b3ed0();
    func_020b3798(p0);
    func_020b2828(p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        func_0209ae30(t0);
    }
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

#pragma thumb reset
