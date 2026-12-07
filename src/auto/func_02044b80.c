/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117838[];
s32 func_02044bec();

void func_02044b80(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_02044bec(*(u32 *)((u8 *)data_02117838 + 0x4), p0, p1, p2, p3);
}

#pragma thumb reset
