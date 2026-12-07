/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210aad0[];
s32 func_020638f8();
s32 func_02069a0c();
s32 func_02038344();
s32 func_020632a8();

s32 func_02064398(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210aad0;
    func_020638f8(p0, data_0210aad0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x188);
    if (t0 != 0) {
        func_02069a0c(t0);
        func_02038344(t0);
    }
    func_020632a8(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
