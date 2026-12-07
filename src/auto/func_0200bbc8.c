/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210396c[];
extern u8 data_02118c0c[];
s32 func_02064bf8();

s32 func_0200bbc8(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210396c;
    func_02064bf8(data_02118c0c, 0x522b6cb5, 0);
    return (s32)p0;
}

#pragma thumb reset
