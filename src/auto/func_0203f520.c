/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021155d8[];
s32 func_0203f35c();
extern u8 data_021165ec[];

void func_0203f520(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        func_0203f35c(data_021155d8, p1, 1);
        return;
    }
    func_0203f35c(data_021165ec);
}

#pragma thumb reset
