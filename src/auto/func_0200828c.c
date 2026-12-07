/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021031bc[];
s32 func_020e2a38();

void func_0200828c(u8 *p0, u8 *p1) {
    func_020e2a38(*(u32 *)p1, data_021031bc, *(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
