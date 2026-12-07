/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
extern u8 data_0210ec1c[];
s32 func_020d683c();

void func_02093d1c(s32 p0, s32 p1) {
    s32 t0 = func_020996c0();
    func_020d683c(p0, p1, data_0210ec1c, *(u32 *)((u8 *)t0 + 0x678));
}

#pragma thumb reset
