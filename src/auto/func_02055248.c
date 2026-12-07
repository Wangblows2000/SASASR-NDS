/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149ac[];
s32 func_0206c650();

void func_02055248(s32 p0, s32 p1) {
    func_0206c650(((u8 *)p1 + 0x14), *(u32 *)data_021149ac);
}

#pragma thumb reset
