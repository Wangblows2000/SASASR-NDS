/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d712c();
extern u8 data_0211eb60[];

void func_02077e50(s32 p0) {
    func_020d712c(data_0211eb60, p0, 0);
}

#pragma thumb reset
