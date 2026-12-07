/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120280[];
s32 func_0207e7a8();
void func_0207e1f4();
s32 func_0208e3c4();

s32 func_0207e1ac(s32 p0, s32 p1, s32 p2) {
    if ((((u32)(*(u32 *)*(u32 *)((u8 *)*(u32 *)data_02120280 + 0x1c) << 0x18) >> 0x18) - 0xc) > 0x63) {
        s32 t0 = func_0207e7a8();
        return t0;
    }
    func_0207e7a8();
    func_0207e7a8();
    s32 t1 = func_0208e3c4();
    return t1;
}

#pragma thumb reset
