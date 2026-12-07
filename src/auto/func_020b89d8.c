/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021136f0[];
s32 func_020b7110();
extern u8 data_021136d8[];

void func_020b89d8(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        func_020b7110(data_021136f0);
        return;
    }
    func_020b7110(data_021136d8);
}

#pragma thumb reset
