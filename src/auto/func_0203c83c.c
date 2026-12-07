/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107f18[];
extern u8 data_021145c4[];
s32 func_020051b0();
extern u8 data_0210320c[];
extern u8 data_027e0188[];
s32 func_02039bd8();
s32 func_02038344();

s32 func_0203c83c(u8 *p0) {
    *(u32 *)p0 = (u32)data_02107f18;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1b0);
    if (t0 != 0) {
        func_020051b0(*(u32 *)data_021145c4, t0);
    }
    *(u32 *)p0 = (u32)data_0210320c;
    func_02039bd8(*(u32 *)data_027e0188, p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
