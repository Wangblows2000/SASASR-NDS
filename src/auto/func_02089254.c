/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120368[];
s32 func_020c7ff0();

void func_02089254(s32 p0) {
    func_020c7ff0((*(u32 *)data_02120368 + 0xa0), 0, p0);
}

#pragma thumb reset
