/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205e118();

void func_0204bb20(s32 p0, u8 *p1) {
    func_0205e118(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0, 0);
}

#pragma thumb reset
