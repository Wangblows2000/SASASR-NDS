/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120368[];
s32 func_020c677c();

void func_0208926c(s32 p0) {
    func_020c677c((*(u32 *)data_02120368 + 0xa0), p0);
}

#pragma thumb reset
