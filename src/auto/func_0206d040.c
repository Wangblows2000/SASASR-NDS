/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c018[];
s32 func_02069a30();
extern u8 data_0210b190[];

s32 func_0206d040(u8 *p0) {
    func_02069a30(p0, data_0210c018, 9);
    *(u32 *)p0 = (u32)data_0210b190;
    return (s32)p0;
}

#pragma thumb reset
