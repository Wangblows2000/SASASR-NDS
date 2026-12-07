/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210b08c[];
s32 func_0206b4b4();
s32 func_02038344();

s32 func_0206b420(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210b08c;
    func_0206b4b4(p0, data_0210b08c);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
