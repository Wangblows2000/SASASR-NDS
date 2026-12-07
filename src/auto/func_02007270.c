/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b84();
s32 func_02064ba8();

void func_02007270(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        func_02064b84(data_02118c0c, 0x5470613e, 1);
        return;
    }
    func_02064ba8(data_02118c0c, 0x5470613e, 1);
}

#pragma thumb reset
