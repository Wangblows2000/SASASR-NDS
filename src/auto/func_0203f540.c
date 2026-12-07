/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021155d8[];
s32 func_0203f3fc();
extern u8 data_021165ec[];

void func_0203f540(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        func_0203f3fc(data_021155d8);
    }
    if ((2 & (s32)p0) != 0) {
        func_0203f3fc(data_021165ec, p1);
    }
}

#pragma thumb reset
