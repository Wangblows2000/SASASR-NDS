/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205603c();
s32 func_0205e194();

void func_0204bbcc(s32 p0, u8 *p1) {
    func_0205603c(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    func_0205e194();
}

#pragma thumb reset
