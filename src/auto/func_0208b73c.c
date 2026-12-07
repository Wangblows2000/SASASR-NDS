/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
s32 func_020dfbb0();

void func_0208b73c(s32 p0) {
    func_020dfbb0((*(u32 *)((u8 *)data_02120380 + 0x4) + 0x13e0), (*(u32 *)((u8 *)data_02120380 + 0x4) + 0x1c00), p0);
}

#pragma thumb reset
