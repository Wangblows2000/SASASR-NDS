/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02104a14[];
s32 func_02038344();
extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02042734();

s32 func_0201b3ac(u8 *p0) {
    *(u32 *)p0 = (u32)data_02104a14;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c0);
    if (t0 != 0) {
        func_02038344(t0);
    }
    s32 t1 = func_02043154(*(u32 *)data_027e018c);
    func_02042734(t1, p0, 0, 0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
