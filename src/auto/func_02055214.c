/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021151c4[];
s32 func_0206c650();

void func_02055214(s32 p0, s32 p1) {
    s32 v0 = 1;
    if (*(u8 *)((u8 *)*(u32 *)data_021151c4 + 0x11) != 0) {
        v0 = 0;
    }
    func_0206c650(((u8 *)p1 + 0x14), v0, v0);
}

#pragma thumb reset
