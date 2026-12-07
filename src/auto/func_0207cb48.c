/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120274[];
s32 func_020d752c();
s32 func_020cf0cc();
s32 func_0208e3c8();

void func_0207cb48(s32 p0) {
    func_020d752c(*(u32 *)data_02120274, 0xc0);
    func_020cf0cc(*(u32 *)data_02120274, 0, 0xc0);
    func_0208e3c8(1, p0);
}

#pragma thumb reset
