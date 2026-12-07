/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120404[];
s32 func_0208cb60();

void func_0208e3c8(s32 p0, s32 p1) {
    func_0208cb60(*(u32 *)((u8 *)(*(u32 *)data_02120404 + ((s32)p0 << 6)) + 0x4), p1, *(u32 *)data_02120404);
}

#pragma thumb reset
