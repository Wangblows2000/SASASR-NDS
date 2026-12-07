/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204b9c8();
s32 func_02038008();

void func_020558f8(s32 p0, u8 *p1) {
    func_0204b9c8(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_02038008(0, 3, 0, 0);
}

#pragma thumb reset
