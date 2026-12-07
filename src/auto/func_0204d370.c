/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d7c[];
s32 func_0206c650();

void func_0204d370(s32 p0, s32 p1) {
    func_0206c650(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)data_02114d7c + 0x34d));
}

#pragma thumb reset
