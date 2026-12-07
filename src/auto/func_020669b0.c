/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210adb4[];
s32 func_02066e78();
s32 func_020632a8();
s32 func_02038344();

s32 func_020669b0(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210adb4;
    func_02066e78(p0, data_0210adb4);
    func_020632a8(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
