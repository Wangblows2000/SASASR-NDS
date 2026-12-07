/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e3870();

void func_020a85dc(u8 *p0, u8 *p1) {
    func_020e3870(*(u32 *)p0, *(u32 *)p1);
}

#pragma thumb reset
